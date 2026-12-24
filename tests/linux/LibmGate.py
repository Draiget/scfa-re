#!/usr/bin/env python3
"""Added in our engine implementation (dedicated-server plan WPL.13): the scfa_sim objects call no host libm
transcendental outside the reviewed list.

A transcendental from the C library (sin, cos, tan, atan2, exp, log, pow, ...) can round
differently on Windows (UCRT) and Linux (glibc), so the simulation's arithmetic goes through
the engine's own implementations (legacy/math/X87Math). This gate lists every function in the
scfa_sim objects that calls one or takes its address (nm -u, then objdump relocations) and fails on any pair
(symbol, function) that tests/linux/libm_allowlist.txt does not name. A static initialiser counts like any other
function: the simulation reads its constants in every beat. An address that stands in data has no function and is
refused, and so is a symbol that nm names and no relocation explains.

Not seen: a second call of the same symbol in a function that the list names, as an entry allows the function as a
whole, and a call with constant arguments where the compiler puts in the result that it computed itself.

Usage: LibmGate.py <allowlist> <planted object> <object>|@<file with one object per line>...

The planted object is tests/linux/LibmGatePlanted.cpp, compiled as the simulation is. It goes the way of every other
object, and the gate fails unless exactly PLANTED is refused in it.

cmake/ScfaPosix.cmake names the tools in SCFA_NM, SCFA_OBJDUMP and SCFA_CXX (default nm, objdump and clang++), all of
the compiler's own release, and in SCFA_CXX_TARGET the target when it is not the host. A tool has to read every object
it is given: its failure fails the gate. ThinLTO's objects hold LLVM's intermediate code, in which objdump finds no
call, so one that names a transcendental is turned into machine code first. Without that the gate passed on every such
build and had seen nothing. So it also fails when it finds none of the calls that the list allows.
"""
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

NM = os.environ.get("SCFA_NM") or "nm"
OBJDUMP = os.environ.get("SCFA_OBJDUMP") or "objdump"
CXX = os.environ.get("SCFA_CXX") or "clang++"
CXX_TARGET = os.environ.get("SCFA_CXX_TARGET")

TRANSCENDENTALS = {
    "sin", "cos", "tan", "asin", "acos", "atan", "atan2", "exp", "exp2", "expm1", "log", "log2",
    "log10", "log1p", "logb", "pow", "sinh", "cosh", "tanh", "asinh", "acosh", "atanh", "cbrt",
    "erf", "erfc", "hypot", "lgamma", "tgamma",
    # C23, and exp10 of older libraries.
    "sinpi",
    "cospi",
    "tanpi",
    "asinpi",
    "acospi",
    "atanpi",
    "atan2pi",
    "exp10",
    "exp2m1",
    "exp10m1",
    "log2p1",
    "log10p1",
    "logp1",
    "powr",
    "pown",
    "rootn",
    "compoundn",
    "j0",
    "j1",
    "jn",
    "y0",
    "y1",
    "yn",
    # Apple's own names.
    "__sinpi",
    "__cospi",
    "__tanpi",
    "__exp10",
}
TRANSCENDENTALS |= {name + suffix for name in list(TRANSCENDENTALS) for suffix in ("f", "l")}
# sin and cos of one argument, which LLVM merges into one call when math functions don't set errno.
TRANSCENDENTALS |= {"sincos", "sincosf", "sincosl", "__sincos", "__sincosf", "__sincos_stret", "__sincosf_stret"}
TRANSCENDENTALS |= {"__sincospi_stret", "__sincospif_stret", "lgamma_r", "lgammaf_r", "lgammal_r"}

IN_DATA = "(an address in data)"
UNEXPLAINED = "(no call or address found)"
# What tests/linux/LibmGatePlanted.cpp holds.
PLANTED = {
    ("sin", "_GLOBAL__sub_I_LibmGatePlanted.cpp"),
    ("cos", "_GLOBAL__sub_I_LibmGatePlanted.cpp"),
    ("sin", "libm_gate_planted::GuardedSine()"),
    ("sin", IN_DATA),
}


def normalized(function):
    """A demangled name with the demanglers' spacing differences removed ("> >" and ">>"), and
    libc++'s inline namespace as Linux and macOS spell it (std::__1; the NDK's is std::__ndk1). A build with a profile
    puts what a function seldom does into a part of its own, `f(int) (.cold)`: it is of the same function."""
    function = re.sub(r" \(\.cold(\.\d+)?\)$", "", function)
    return re.sub(r"\s+(?=>)", "", function).replace("std::__ndk1::", "std::__1::")


def load_allowlist(path):
    allowed = set()
    for line in open(path, encoding="utf-8"):
        line = line.split("#", 1)[0].strip()
        if line:
            symbol, function = line.split(" ", 1)
            allowed.add((symbol, normalized(function.strip())))
    return allowed


# The compiler's own operations, which become a call of the C library only in the machine code: nm does not list them.
INTRINSIC = re.compile(
    rb"llvm\.(?:sin|cos|tan|asin|acos|atan2?|sinh|cosh|tanh|sincos|exp(?:2|10)?|log(?:2|10)?|pow)\.[fv]"
)


def is_bitcode(obj):
    """True for an object of ThinLTO: LLVM's intermediate code, plain or in Apple's wrapper."""
    with open(obj, "rb") as f:
        return f.read(4) in (b"BC\xc0\xde", b"\xde\xc0\x17\x0b")


def names_intrinsic(obj):
    """True when intermediate code names one of the operations in INTRINSIC."""
    with open(obj, "rb") as f:
        return INTRINSIC.search(f.read()) is not None


def is_mach_o(obj):
    """True for a Mach-O object (macOS), whose C symbols carry a leading '_'."""
    with open(obj, "rb") as f:
        return f.read(4) in (b"\xcf\xfa\xed\xfe", b"\xce\xfa\xed\xfe")


def output(command):
    """The standard output of a tool; the gate fails when the tool does."""
    result = subprocess.run(command, capture_output=True, text=True, check=False)
    if result.returncode != 0:
        sys.exit(f"libm gate: {' '.join(command)} exited with {result.returncode}: {result.stderr.strip()}")
    return result.stdout


def mach_o_names(obj):
    """{address: demangled name} of an object's defined symbols, without the assembler's ltmp labels."""
    names = {}
    listing = output([NM, "-n", "--defined-only", "-C", obj])
    for line in listing.splitlines():
        parts = line.split(" ", 2)
        if len(parts) == 3 and not parts[2].startswith("ltmp"):
            names.setdefault(int(parts[0], 16), parts[2][1:] if parts[2].startswith("_") and parts[2][1:2] != "_" else parts[2])
    return names


def calls(obj):
    """(symbol, demangled caller) for every transcendental this object calls."""
    undefined = output([NM, "-u", obj]).split()
    undefined += [name[1:] for name in undefined if name.startswith("_")]  # Mach-O's leading '_'
    named = not TRANSCENDENTALS.isdisjoint(undefined)
    if not is_bitcode(obj):
        return calls_in_machine_code(obj) if named else set()
    if not named and not names_intrinsic(obj):
        return set()
    with tempfile.TemporaryDirectory() as folder:
        machine_code = os.path.join(folder, "machine-code.o")
        target = [f"--target={CXX_TARGET}"] if CXX_TARGET else []
        output([CXX, *target, "-c", "-x", "ir", obj, "-o", machine_code, "-Wno-override-module"])
        return calls_in_machine_code(machine_code)


def calls_in_machine_code(obj):
    """(symbol, caller) for every transcendental that an ELF or Mach-O object calls or keeps the address of."""
    mach_o = is_mach_o(obj)
    code = set()
    listing = output([OBJDUMP, "-dr", "--no-show-raw-insn", "-C", obj])
    names = mach_o_names(obj) if mach_o else {}
    found, function, section = set(), "?", ""
    for line in listing.splitlines():
        if line.startswith("Disassembly of section "):
            section = line[len("Disassembly of section "):].rstrip(":")
            code.add(section.rpartition(",")[2])  # Mach-O: "__TEXT,__text" here and "__text" with the relocations
            continue
        head = re.match(r"^([0-9a-f]+) <(.*)>:$", line)
        if head:
            function = head.group(2)
            if mach_o:
                # Apple's assembler labels each section's start ltmpN; the function there is the
                # symbol at that address, and the static initialisers in __StaticInit have none.
                if function.startswith("ltmp"):
                    function = names.get(int(head.group(1), 16), function)
                if function.startswith("ltmp") and section.endswith("__StaticInit"):
                    function = "_GLOBAL__sub_I_"
                if function.startswith("__GLOBAL__"):
                    function = function[1:]
            continue
        symbol = referred(line, mach_o)
        if symbol in TRANSCENDENTALS:
            found.add((symbol, normalized(function)))
    section = ""
    for line in output([OBJDUMP, "-r", obj]).splitlines():
        if line.startswith("RELOCATION RECORDS FOR ["):
            section = line[len("RELOCATION RECORDS FOR [") :].rstrip(":").rstrip("]")
        elif section not in code and (symbol := referred(line, mach_o)) in TRANSCENDENTALS:
            found.add((symbol, IN_DATA))
    explained = {symbol for symbol, _ in found}
    undefined = {name.removeprefix("_") if mach_o else name for name in output([NM, "-u", obj]).split()}
    found.update((symbol, UNEXPLAINED) for symbol in undefined & TRANSCENDENTALS - explained)
    return found


def referred(line, mach_o):
    """The symbol that a relocation in a line of objdump names, of whatever kind it is, or None."""
    relocation = re.search(r"\b(?:ARM64_RELOC|X86_64_RELOC|R_X86_64|R_AARCH64)_\w+\s+(\S+?)(?:[-+]0x[0-9a-f]+)?$", line)
    if not relocation:
        return None
    return relocation.group(1).removeprefix("_") if mach_o else relocation.group(1)


def objects(arguments):
    """The object paths, with each @<file> argument replaced by the lines of that file."""
    for argument in arguments:
        if argument.startswith("@"):
            with open(argument[1:], encoding="utf-8") as listing:
                yield from (line.strip() for line in listing if line.strip())
        else:
            yield argument


def main():
    if {normalized(name) for name in ("f(int)", "f(int) (.cold)", "f(int) (.cold.1)")} != {"f(int)"}:
        sys.exit("libm gate: the part of a function that seldom runs counts as another function")
    allowed = load_allowlist(sys.argv[1])
    unexpected = []
    planted, *paths = objects(sys.argv[2:])
    with ThreadPoolExecutor(os.cpu_count()) as pool:  # each thread waits for the tools of one object
        found = list(pool.map(calls, [planted, *paths]))
    for obj, pairs in zip([planted, *paths], found, strict=True):
        for symbol, function in sorted(pairs):
            if (symbol, function) not in allowed:
                unexpected.append((symbol, function, obj))
    refused = {(symbol, function) for symbol, function, obj in unexpected if obj == planted}
    if refused != PLANTED:
        sys.exit(f"libm gate: in {planted} it refuses {sorted(refused)} and not {sorted(PLANTED)}")
    unexpected = [f"{symbol} {function}    ({obj})" for symbol, function, obj in unexpected if obj != planted]
    if not any(allowed.intersection(pairs) for pairs in found):
        sys.exit(f"libm gate: not one reviewed call is in these {len(paths)} objects, so the gate cannot read them")
    if unexpected:
        print("libm gate: transcendental calls not in tests/linux/libm_allowlist.txt:")
        for line in unexpected:
            print("  " + line)
        return 1
    print(f"libm gate: {len(paths)} objects, no unreviewed transcendental call")
    return 0


if __name__ == "__main__":
    sys.exit(main())
