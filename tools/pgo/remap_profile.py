#!/usr/bin/env python3
"""Fit a stored LLVM profile to the folder this source tree is built in.

The compiler names a file-local function in a profile as `<source path>;<symbol>`, with the path exactly as it was
given on the command line. On Windows the symbol of anything inside an anonymous namespace also carries a hash of
that path (`?A0x1937BE35@`). A profile recorded in one folder therefore matches no file-local function of a build made
in another folder: those functions are compiled as if they had never been profiled.

This script writes a copy of the profile whose names say this tree's paths:

    remap_profile.py --profdata <llvm-profdata> --in stored.profdata --out local.profdata --source-dir <tree> \
        [--deps-dir <folder>] [--unrun cold|local|all]

A recorded file keeps its place under the recorded tree's root whether it is in this tree yet or not: the build
fetches some dependencies only after the profile is fitted. `--deps-dir` names the dependencies folder when the
build keeps it outside the tree.

It needs no module outside the standard library. When something does not fit (a hash it cannot reproduce, a file
recorded outside the tree that it cannot find) it leaves those names as they are and says so; a name left alone only
loses its own counts. The build runs it when it configures (cmake/ScfaPgoRemap.cmake); test_remap_profile.py holds
its tests.
"""
import argparse
import collections
import os
import re
import subprocess
import sys

M64 = (1 << 64) - 1
P32_1, P32_2, P32_3 = 0x9E3779B1, 0x85EBCA77, 0xC2B2AE3D
P64_1, P64_2, P64_3 = 0x9E3779B185EBCA87, 0xC2B2AE3D27D4EB4F, 0x165667B19E3779F9
P64_4, P64_5 = 0x85EBCA77C2B2AE63, 0x27D4EB2F165667C5
PMX1, PMX2 = 0x165667919E3779F9, 0x9FB21C651E98DF25

# The default secret of XXH3, which is what the compiler hashes a path with.
SECRET = bytes.fromhex(
    "b8fe6c3923a44bbe7c01812cf721ad1cded46de9839097db7240a4a4b7b3671f"
    "cb79e64eccc0e578825ad07dccff7221b8084674f743248ee03590e6813a264c"
    "3c2852bb91c300cb88d0658b1b532ea371644897a20df94e3819ef46a9deacd8"
    "a8fa763fe39c343ff9dcbbc7c70b4f1d8a51e04bcdb45931c89f7ec9d9787364"
    "eac5ac8334d3ebc3c581a0fffa1363eb170ddd51b7f0da49d316552629d4689e"
    "2b16be587d47a1fc8ff8b8d17ad031ce45cb3a8f95160428afd7fbcabb4b407e"
)


def _r32(b, i):
    return int.from_bytes(b[i:i + 4], "little")


def _r64(b, i):
    return int.from_bytes(b[i:i + 8], "little")


def _fold(a, b):
    p = a * b
    return (p & M64) ^ (p >> 64)


def _avalanche(h):
    h ^= h >> 37
    h = (h * PMX1) & M64
    return h ^ (h >> 32)


def _avalanche64(h):
    h ^= h >> 33
    h = (h * P64_2) & M64
    h ^= h >> 29
    h = (h * P64_3) & M64
    return h ^ (h >> 32)


def _mix16(d, i, s):
    return _fold(_r64(d, i) ^ _r64(SECRET, s), _r64(d, i + 8) ^ _r64(SECRET, s + 8))


def _accumulate(acc, d, i, s):
    for k in range(8):
        v = _r64(d, i + 8 * k)
        key = v ^ _r64(SECRET, s + 8 * k)
        acc[k ^ 1] = (acc[k ^ 1] + v) & M64
        acc[k] = (acc[k] + (key & 0xFFFFFFFF) * (key >> 32)) & M64


def xxh3_64(d):
    """XXH3, 64 bits, seed 0."""
    n = len(d)
    if n == 0:
        return _avalanche64(_r64(SECRET, 56) ^ _r64(SECRET, 64))
    if n <= 3:
        combined = (d[0] << 16) | (d[n >> 1] << 24) | d[n - 1] | (n << 8)
        return _avalanche64(combined ^ (_r32(SECRET, 0) ^ _r32(SECRET, 4)))
    if n <= 8:
        v = _r32(d, n - 4) + (_r32(d, 0) << 32)
        h = v ^ (_r64(SECRET, 8) ^ _r64(SECRET, 16))
        h ^= (((h << 49) | (h >> 15)) & M64) ^ (((h << 24) | (h >> 40)) & M64)
        h = (h * PMX2) & M64
        h ^= (h >> 35) + n
        h = (h * PMX2) & M64
        return h ^ (h >> 28)
    if n <= 16:
        lo = _r64(d, 0) ^ (_r64(SECRET, 24) ^ _r64(SECRET, 32))
        hi = _r64(d, n - 8) ^ (_r64(SECRET, 40) ^ _r64(SECRET, 48))
        swapped = int.from_bytes(lo.to_bytes(8, "little"), "big")
        return _avalanche((n + swapped + hi + _fold(lo, hi)) & M64)
    if n <= 128:
        acc = (n * P64_1) & M64
        if n > 32:
            if n > 64:
                if n > 96:
                    acc += _mix16(d, 48, 96) + _mix16(d, n - 64, 112)
                acc += _mix16(d, 32, 64) + _mix16(d, n - 48, 80)
            acc += _mix16(d, 16, 32) + _mix16(d, n - 32, 48)
        acc += _mix16(d, 0, 0) + _mix16(d, n - 16, 16)
        return _avalanche(acc & M64)
    if n <= 240:
        acc = (n * P64_1) & M64
        for k in range(8):
            acc += _mix16(d, 16 * k, 16 * k)
        acc = _avalanche(acc & M64)
        for k in range(8, n // 16):
            acc += _mix16(d, 16 * k, 16 * (k - 8) + 3)
        acc += _mix16(d, n - 16, 136 - 17)
        return _avalanche(acc & M64)
    acc = [P32_3, P64_1, P64_2, P64_3, P64_4, P32_2, P64_5, P32_1]
    stripes_per_block = (len(SECRET) - 64) // 8
    block = 64 * stripes_per_block
    blocks = (n - 1) // block
    for b in range(blocks):
        for s in range(stripes_per_block):
            _accumulate(acc, d, b * block + 64 * s, 8 * s)
        for k in range(8):
            a = acc[k]
            a ^= a >> 47
            a ^= _r64(SECRET, len(SECRET) - 64 + 8 * k)
            acc[k] = (a * P32_1) & M64
    for s in range(((n - 1) - block * blocks) // 64):
        _accumulate(acc, d, blocks * block + 64 * s, 8 * s)
    _accumulate(acc, d, n - 64, len(SECRET) - 64 - 7)
    h = (n * P64_1) & M64
    for k in range(4):
        h += _fold(acc[2 * k] ^ _r64(SECRET, 11 + 16 * k), acc[2 * k + 1] ^ _r64(SECRET, 11 + 16 * k + 8))
    return _avalanche(h & M64)


def anon_hash(path_bytes):
    """The hash in `?A0x<hash>@` for a source file given to the compiler as `path_bytes`."""
    return "%X" % (xxh3_64(path_bytes) & 0xFFFFFFFF)


SOURCE_SUFFIXES = (".cpp", ".c", ".cc", ".cxx", ".m", ".mm")
# The folder of the tree that holds the dependencies, fetched ones included.
DEPS_TOP = "dependencies"
NAME_WITH_PATH = re.compile(r"^([^;\n#:][^;\n]*\.(?:cpp|cxx|cc|c|mm|m|inl|hpp|h));", re.M | re.I)
ANON = re.compile(r"\?A0x([0-9A-F]{1,8})@")


# One function of a text profile, up to the blank line that ends it: its name, its counters, the rest. Lines end as
# llvm-profdata wrote them, which on Windows is with a carriage return.
_EOL = r"\r?\n"
RECORD = re.compile(
    r"^([^#:\r\n][^\r\n]*)" + _EOL + "# Func Hash:" + _EOL + r"[^\r\n]*" + _EOL + "# Num Counters:" + _EOL + r"[^\r\n]*" + _EOL +
    "# Counter Values:" + _EOL + "((?:[0-9]+" + _EOL + ")+)(?:[^\r\n]+" + _EOL + ")*(?:" + _EOL + ")?", re.M)


def is_local_name(name):
    """A name the compiler builds from the source path: a file-local function, or anything in an anonymous namespace."""
    return bool(NAME_WITH_PATH.match(name) or ANON.search(name))


def leave_out_unrun(text, which, log=print):
    """The profile's text without the functions the recording never ran: "local" drops the file-local ones, "all"
    every one. The compiler builds a function it finds no record for as it would without a profile; one whose record
    is all zeros it builds as code that never runs."""
    unrun = [0, 0]

    def record_sub(m):
        if m.group(2).strip("0\r\n"):
            return m.group(0)
        unrun[0] += 1
        if which == "local" and not is_local_name(m.group(1)):
            return m.group(0)
        unrun[1] += 1
        return ""

    out = RECORD.sub(record_sub, text)
    log("remap_profile: %d of the %d functions the recording never ran are left out (--unrun %s)" % (unrun[1], unrun[0], which))
    return out, unrun[1]


def _native(path, sep):
    return path.replace("/", sep).replace("\\", sep)


def _as_text(fs_path):
    """A file-system path as it stands in the profile's text, which holds one character per byte."""
    return fs_path.encode("utf-8").decode("latin-1")


def _as_fs(text_path):
    return text_path.encode("latin-1").decode("utf-8", "replace")


class Tree:
    """Where a path under the recorded root lies in this build: in the source tree, or in the dependencies folder
    when the build keeps that outside the tree."""

    def __init__(self, source_dir, deps_dir=None):
        self.source_dir = source_dir
        inside = os.path.join(source_dir, DEPS_TOP)
        same = not deps_dir or os.path.normcase(os.path.abspath(deps_dir)) == os.path.normcase(os.path.abspath(inside))
        self.deps_dir = None if same else deps_dir.rstrip("\\/")

    def _outside(self, tail):
        return self.deps_dir is not None and len(tail) > 1 and tail[0] == DEPS_TOP

    def top_dir(self, top):
        """The folder of this build that holds the recorded root's folder `top`."""
        if self.deps_dir is not None and top == DEPS_TOP:
            return self.deps_dir
        return os.path.join(self.source_dir, _as_fs(top))

    def fs(self, tail):
        """The file-system path of `tail`, the parts of a path under the root as the profile's text holds them."""
        if self._outside(tail):
            return os.path.join(self.deps_dir, *[_as_fs(p) for p in tail[1:]])
        return os.path.join(self.source_dir, *[_as_fs(p) for p in tail])

    def text(self, tail, sep):
        """The same path as the build names it, with the recorded path's separator."""
        if self._outside(tail):
            return _native(_as_text(self.deps_dir), sep) + sep + sep.join(tail[1:])
        return _native(_as_text(self.source_dir), sep) + sep + sep.join(tail)


def plan_paths(old_paths, tree, search_dirs):
    """Old path -> this build's path: by the longest tail of the old path that names a file here, else by the file's
    name under the dependencies, else, under the recorded root, by its place there (a file not fetched yet)."""
    by_name = None
    plan, roots, waiting = {}, collections.Counter(), []
    for old in old_paths:
        sep = "\\" if "\\" in old else "/"
        parts = [p for p in re.split(r"[\\/]", old) if p]
        new = None
        for k in range(1, len(parts) - 1):
            tail = parts[k:]
            if os.path.isfile(tree.fs(tail)):
                new = tree.text(tail, sep)
                roots[sep.join(parts[:k])] += 1
                break
        if new is None and len(parts) >= 2:
            if by_name is None:
                by_name = collections.defaultdict(list)
                for top in search_dirs:
                    for folder, _dirs, files in os.walk(tree.top_dir(top)):
                        for f in files:
                            if f.lower().endswith(SOURCE_SUFFIXES):
                                by_name[f.lower()].append(os.path.join(folder, f))
            best, best_len, tied = None, 1, False
            for cand in by_name.get(_as_fs(parts[-1]).lower(), ()):
                cparts = [p for p in re.split(r"[\\/]", _as_text(cand)) if p]
                same = 0
                while same < min(len(parts), len(cparts)) and parts[-1 - same].lower() == cparts[-1 - same].lower():
                    same += 1
                if same > best_len:
                    best, best_len, tied = cand, same, False
                elif same == best_len:
                    tied = True
            if best is not None and not tied:
                new = _native(_as_text(best), sep)
        if new is not None:
            plan[old] = new
        else:
            waiting.append((old, sep, parts))
    placed = 0
    if roots:
        # Not here, and nothing of that name among the dependencies: under the recorded root it keeps its place, so
        # a dependency the build fetches after this fit still finds its names.
        root = [p for p in re.split(r"[\\/]", roots.most_common(1)[0][0]) if p]
        for old, sep, parts in waiting:
            if len(parts) > len(root) and parts[:len(root)] == root:
                plan[old] = tree.text(parts[len(root):], sep)
                placed += 1
    return plan, roots, placed


def remap_text(text, source_dir, search_dirs=(DEPS_TOP,), log=print, deps_dir=None):
    """The profile's text with this tree's paths. `text` holds one character per byte (latin-1)."""
    tree = Tree(source_dir, deps_dir)
    old_paths = sorted(set(NAME_WITH_PATH.findall(text)))
    if not old_paths:
        log("remap_profile: the profile names no source paths; nothing to do")
        return text, dict(files=0, mapped=0, names=0, hashes=0)
    plan, roots, placed = plan_paths(old_paths, tree, search_dirs)
    same = sum(1 for o, n in plan.items() if o == n)
    hashes = {}
    if ANON.search(text):
        # The hash the compiler put in a file's symbols must be the one this script computes for the recorded path.
        seen = collections.defaultdict(set)
        for m in re.finditer(r"^([^;\n#:][^;\n]*);([^\n]*)$", text, re.M):
            if m.group(1) in plan:
                seen[m.group(1)].update(ANON.findall(m.group(2).rsplit(":", 1)[0]))
        checked = wrong = 0
        for old, found in seen.items():
            if found:
                checked += 1
                if anon_hash(old.encode("latin-1")) not in found:
                    wrong += 1
        if checked == 0 or wrong * 20 > checked:
            log("remap_profile: WARNING: the anonymous-namespace hash of %d of %d recorded files is not the one this "
                "script computes; those names stay as recorded" % (wrong, checked))
        else:
            for old, new in plan.items():
                hashes[anon_hash(old.encode("latin-1"))] = anon_hash(new.encode("latin-1"))
            # Files with no file-local function of their own in the profile can still lend an anonymous type to a
            # name: give every source file under the recorded root its pair too.
            if roots:
                old_root = roots.most_common(1)[0][0]
                sep = "\\" if "\\" in old_root else "/"
                tops = sorted({re.split(r"[\\/]", o[len(old_root) + 1:])[0] for o in plan if o.startswith(old_root + sep)})
                for top in tops:
                    top_dir = tree.top_dir(top)
                    for folder, _dirs, files in os.walk(top_dir):
                        below = os.path.relpath(folder, top_dir)
                        below = [] if below == "." else re.split(r"[\\/]", _as_text(below))
                        for f in files:
                            if f.lower().endswith(SOURCE_SUFFIXES):
                                tail = [top] + below + [_as_text(f)]
                                old_hash = anon_hash((old_root + sep + sep.join(tail)).encode("latin-1"))
                                hashes.setdefault(old_hash, anon_hash(tree.text(tail, sep).encode("latin-1")))
    names = [0]

    def path_sub(m):
        new = plan.get(m.group(1))
        if new is None:
            return m.group(0)
        names[0] += 1
        return new + ";"

    out = NAME_WITH_PATH.sub(path_sub, text)
    swapped = [0]

    def hash_sub(m):
        new = hashes.get(m.group(1))
        if new is None:
            return m.group(0)
        swapped[0] += 1
        return "?A0x%s@" % new

    if hashes:
        out = ANON.sub(hash_sub, out)
    missing = [o for o in old_paths if o not in plan]
    log("remap_profile: %d recorded source files, %d found in this tree (%d already at this path), %d names moved, "
        "%d anonymous-namespace hashes swapped" % (len(old_paths), len(plan) - placed, same, names[0], swapped[0]))
    if placed:
        log("remap_profile: %d recorded files are not in this tree yet and were given their place in it" % placed)
    if missing:
        log("remap_profile: %d recorded files are not in this tree and keep their names, the first: %s"
            % (len(missing), missing[0]))
    return out, dict(files=len(old_paths), mapped=len(plan), names=names[0], hashes=swapped[0])


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--profdata", required=True, help="llvm-profdata of the toolchain that builds")
    ap.add_argument("--in", dest="src", required=True, help="the stored profile")
    ap.add_argument("--out", required=True, help="the profile to write")
    ap.add_argument("--source-dir", required=True, help="the source tree, as the build names it")
    ap.add_argument("--deps-dir", help="the dependencies folder, when the build keeps it outside the source tree")
    ap.add_argument("--unrun", choices=("cold", "local", "all"), default="cold",
                    help="functions the recording never ran: keep their zero counts (cold), or leave out the "
                         "file-local ones (local) or all of them (all), which builds them as unprofiled code")
    args = ap.parse_args(argv)
    source_dir = args.source_dir.rstrip("\\/")
    text_in, text_out, made = args.out + ".in.proftext", args.out + ".proftext", args.out + ".tmp"
    try:
        os.makedirs(os.path.dirname(os.path.abspath(args.out)), exist_ok=True)
        subprocess.run([args.profdata, "merge", "--text", "-o", text_in, args.src], check=True)
        with open(text_in, encoding="latin-1", newline="") as f:
            text = f.read()
        out, stats = remap_text(text, source_dir, deps_dir=args.deps_dir)
        if stats["files"] and not stats["mapped"]:
            print("remap_profile: none of the recorded source files is in %s" % source_dir)
            return 3
        if args.unrun != "cold":
            out, _left_out = leave_out_unrun(out, args.unrun)
        with open(text_out, "w", encoding="latin-1", newline="") as f:
            f.write(out)
        subprocess.run([args.profdata, "merge", "-o", made, text_out], check=True)
        os.replace(made, args.out)
    except (OSError, subprocess.CalledProcessError) as e:
        print("remap_profile: %s" % e)
        return 2
    finally:
        for leftover in (text_in, text_out, made):
            if os.path.exists(leftover):
                os.remove(leftover)
    return 0


if __name__ == "__main__":
    sys.exit(main())
