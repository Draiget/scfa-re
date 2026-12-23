#!/usr/bin/env python3
"""Tests of remap_profile.py: python -m unittest discover -s tools/pgo -p "test_*.py"."""
import os
import re
import shutil
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import remap_profile as rp  # noqa: E402

# (path as given to clang-cl 22.1.7, the hash in the symbol of a function in its anonymous namespace): 5 to 241
# characters, one on each side of every length at which the hash changes its method, and one outside ASCII.
_D40 = "d" * 40 + "\\"
COMPILER_VECTORS = [
    ("a.cpp", "5B3FF31B"),
    ("aaaa.cpp", "2FC65B02"),
    ("aaaaa.cpp", "D3530956"),
    ("rel\\b.cpp", "E05DDE90"),
    ("src\\" + "d" * 6 + "\\a.cpp", "9BB4EAF9"),
    ("src\\" + "d" * 7 + "\\a.cpp", "D482C7C5"),
    ("src\\" + "d" * 22 + "\\a.cpp", "517896D3"),
    ("src\\" + "d" * 23 + "\\a.cpp", "C200A6BC"),
    ("src\\" + _D40 + "d" * 13 + "\\a.cpp", "AF3216FA"),
    ("src\\" + _D40 + "d" * 14 + "\\a.cpp", "EEC1361"),
    ("src\\" + _D40 * 2 + "dddd\\a.cpp", "CA80A737"),
    ("src\\" + _D40 * 2 + "ddddd\\a.cpp", "15BBEF26"),
    ("src\\" + _D40 * 2 + "d" * 36 + "\\a.cpp", "E63B6851"),
    ("src\\" + _D40 * 2 + "d" * 37 + "\\a.cpp", "99E9AF4A"),
    ("src\\" + _D40 * 4 + "d" * 26 + "\\a.cpp", "7C173464"),
    ("src\\" + _D40 * 5 + "d" * 25 + "\\a.cpp", "3F2B745B"),
    ("src\\" + _D40 * 5 + "d" * 26 + "\\a.cpp", "9B6EC456"),
    # A folder name outside ASCII: the compiler hashes the path's UTF-8 bytes.
    ("src\\\u0434\u043e\u043c \u0438\u0433\u0440\u044b\\a.cpp", "9EABBFF8"),
]


def record(name, count=7, targets=()):
    """One function of a text profile, with the targets of one indirect call when given."""
    text = "%s\n# Func Hash:\n1\n# Num Counters:\n1\n# Counter Values:\n%d\n" % (name, count)
    if targets:
        text += "# Num Value Kinds:\n1\n# ValueKind = IPVK_IndirectCallTarget:\n0\n# NumValueSites:\n1\n%d\n" % len(targets)
        text += "".join("%s:%d\n" % t for t in targets)
    return text + "\n"


def quiet(*_):
    pass


class RemapProfile(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.tree = os.path.join(self.tmp.name, "tree")
        for rel in ("src/lua/LuaObject.cpp", "src/moho/sim/Sim.cpp", "dependencies/zstd/lib/common/xxhash.c"):
            path = os.path.join(self.tree, *rel.split("/"))
            os.makedirs(os.path.dirname(path), exist_ok=True)
            open(path, "w").close()
        self.win_tree = self.tree.replace("/", "\\")
        self.posix_tree = self.tree.replace("\\", "/")

    def tearDown(self):
        self.tmp.cleanup()

    def test_hash_is_the_compilers(self):
        for path, want in COMPILER_VECTORS:
            self.assertEqual(rp.anon_hash(path.encode()), want, "a path of %d characters" % len(path))

    def test_windows_profile(self):
        old = "F:\\rec\\tree\\src\\lua\\LuaObject.cpp"
        new = self.win_tree + "\\src\\lua\\LuaObject.cpp"
        old_hash, new_hash = rp.anon_hash(old.encode()), rp.anon_hash(new.encode())
        local = "%s;?Mark@?A0x%s@@YAXXZ" % (old, old_hash)
        text = ":ir\n" + record(local) + record("?Outer@@YAXU?$less@UKey@?A0x%s@@@std@@@Z" % old_hash, 3, [(local, 5), ("memcpy", 2)])
        out, stats = rp.remap_text(text, self.tree, log=quiet)
        self.assertEqual(out, text.replace(old, new).replace(old_hash, new_hash))
        self.assertEqual((stats["files"], stats["mapped"], stats["names"], stats["hashes"]), (1, 1, 2, 3))

    def test_windows_hash_of_a_file_without_local_functions(self):
        # Sim.cpp has no file-local function in the profile, but lends an anonymous type to an exported name.
        old_root = "F:\\rec\\tree"
        lua = "%s\\src\\lua\\LuaObject.cpp" % old_root
        lua_hash = rp.anon_hash(lua.encode())
        sim_old = rp.anon_hash(("%s\\src\\moho\\sim\\Sim.cpp" % old_root).encode())
        sim_new = rp.anon_hash((self.win_tree + "\\src\\moho\\sim\\Sim.cpp").encode())
        text = ":ir\n" + record("%s;?Mark@?A0x%s@@YAXXZ" % (lua, lua_hash)) + record("?Sort@@YAXU?$less@UKey@?A0x%s@@@std@@@Z" % sim_old)
        out, stats = rp.remap_text(text, self.tree, log=quiet)
        self.assertIn("?A0x%s@" % sim_new, out)
        self.assertNotIn("?A0x%s@" % sim_old, out)

    def test_windows_hash_this_script_cannot_reproduce_stays(self):
        old = "F:\\rec\\tree\\src\\lua\\LuaObject.cpp"
        text = ":ir\n" + record("%s;?Mark@?A0x12345678@@YAXXZ" % old)
        out, stats = rp.remap_text(text, self.tree, log=quiet)
        self.assertEqual(out, text.replace(old, self.win_tree + "\\src\\lua\\LuaObject.cpp"))
        self.assertEqual(stats["hashes"], 0)

    def test_linux_profile(self):
        text = ":ir\n" + record("/rec/tree/src/lua/LuaObject.cpp;_ZN12_GLOBAL__N_14MarkEv") + record("main", 1)
        out, stats = rp.remap_text(text, self.tree, log=quiet)
        self.assertEqual(out, text.replace("/rec/tree", self.posix_tree))
        self.assertEqual((stats["names"], stats["hashes"]), (1, 0))

    def test_file_outside_the_recorded_tree_that_is_nowhere_keeps_its_name(self):
        text = ":ir\n" + record("/other/place/Old.cpp;_ZL4Helpv") + record("/rec/tree/src/lua/LuaObject.cpp;_ZL4Markv")
        out, stats = rp.remap_text(text, self.tree, log=quiet)
        self.assertIn("/other/place/Old.cpp;_ZL4Helpv\n", out)
        self.assertIn(self.posix_tree + "/src/lua/LuaObject.cpp;_ZL4Markv\n", out)
        self.assertEqual((stats["files"], stats["mapped"]), (2, 1))

    def test_dependency_that_is_not_fetched_yet_takes_its_place(self):
        # The build fetches some dependencies after the profile is fitted: their names must fit all the same.
        said = []
        text = ":ir\n" + record("/rec/tree/dependencies/monocypher/src/monocypher.c;crypto_wipe") + \
            record("/rec/tree/src/lua/LuaObject.cpp;_ZL4Markv")
        out, stats = rp.remap_text(text, self.tree, log=said.append)
        self.assertEqual(out, text.replace("/rec/tree", self.posix_tree))
        self.assertEqual((stats["files"], stats["mapped"]), (2, 2))
        self.assertTrue(any("1 recorded files are not in this tree yet" in line for line in said), said)

    def test_windows_dependency_that_is_not_fetched_yet(self):
        old = "F:\\rec\\tree\\dependencies\\monocypher\\src\\monocypher.c"
        new = self.win_tree + "\\dependencies\\monocypher\\src\\monocypher.c"
        lua = "F:\\rec\\tree\\src\\lua\\LuaObject.cpp"
        text = ":ir\n" + record("%s;?Wipe@?A0x%s@@YAXXZ" % (old, rp.anon_hash(old.encode()))) + \
            record("%s;?Mark@?A0x%s@@YAXXZ" % (lua, rp.anon_hash(lua.encode())))
        out, stats = rp.remap_text(text, self.tree, log=quiet)
        self.assertIn("%s;?Wipe@?A0x%s@@YAXXZ\n" % (new, rp.anon_hash(new.encode())), out)
        self.assertEqual((stats["names"], stats["hashes"]), (2, 2))

    def test_dependencies_kept_outside_the_tree(self):
        # The build names a dependency by the folder it compiles it from, also when the tree has a copy of its own.
        deps = os.path.join(self.tmp.name, "shared deps")
        os.makedirs(os.path.join(deps, "zstd", "lib", "common"))
        open(os.path.join(deps, "zstd", "lib", "common", "xxhash.c"), "w").close()
        posix_deps = deps.replace("\\", "/")
        text = ":ir\n" + record("/rec/tree/dependencies/zstd/lib/common/xxhash.c;XXH_read32") + \
            record("/rec/tree/dependencies/monocypher/src/monocypher.c;crypto_wipe") + \
            record("/rec/tree/src/lua/LuaObject.cpp;_ZL4Markv")
        out, stats = rp.remap_text(text, self.tree, log=quiet, deps_dir=deps)
        self.assertIn(posix_deps + "/zstd/lib/common/xxhash.c;XXH_read32\n", out)
        self.assertIn(posix_deps + "/monocypher/src/monocypher.c;crypto_wipe\n", out)
        self.assertIn(self.posix_tree + "/src/lua/LuaObject.cpp;_ZL4Markv\n", out)
        # The folder inside the tree, named as the dependencies folder, changes nothing.
        inside, _ = rp.remap_text(text, self.tree, log=quiet, deps_dir=os.path.join(self.tree, "dependencies"))
        self.assertEqual(inside, text.replace("/rec/tree", self.posix_tree))

    def test_dependency_recorded_outside_the_tree(self):
        text = ":ir\n" + record("F:\\rec\\deps-zstd157\\lib\\common\\xxhash.c;XXH_read32")
        out, stats = rp.remap_text(text, self.tree, log=quiet)
        self.assertIn(self.win_tree + "\\dependencies\\zstd\\lib\\common\\xxhash.c;XXH_read32\n", out)

    def test_profile_without_paths(self):
        text = ":ir\n" + record("main")
        out, stats = rp.remap_text(text, self.tree, log=quiet)
        self.assertEqual(out, text)
        self.assertEqual(stats["names"], 0)

    def test_tree_in_a_folder_with_a_name_outside_ascii(self):
        tree = os.path.join(self.tmp.name, "\u0434\u043e\u043c \u0438\u0433\u0440\u044b")
        os.makedirs(os.path.join(tree, "src", "lua"))
        open(os.path.join(tree, "src", "lua", "LuaObject.cpp"), "w").close()
        old = "F:\\rec\\tree\\src\\lua\\LuaObject.cpp"
        new = tree.replace("/", "\\") + "\\src\\lua\\LuaObject.cpp"
        text = ":ir\n" + record("%s;?Mark@?A0x%s@@YAXXZ" % (old, rp.anon_hash(old.encode())))
        out, stats = rp.remap_text(text, tree, log=quiet)
        # The text holds one character per byte, so the name the compiler will look up is the path in UTF-8.
        want = "%s;?Mark@?A0x%s@@YAXXZ\n" % (new, rp.anon_hash(new.encode("utf-8")))
        self.assertIn(want.encode("utf-8"), out.encode("latin-1"))
        self.assertEqual((stats["names"], stats["hashes"]), (1, 1))

    def test_profile_already_at_this_path(self):
        text = ":ir\n" + record(self.posix_tree + "/src/lua/LuaObject.cpp;_ZL4Markv")
        out, stats = rp.remap_text(text, self.tree, log=quiet)
        self.assertEqual(out, text)


class LeaveOutUnrun(unittest.TestCase):
    """Functions the recording never ran, taken out of the profile so the compiler builds them as unprofiled code."""

    def setUp(self):
        self.local_ran = record("/tree/src/lua/LuaObject.cpp;_ZL4Markv", 7)
        self.local_unrun = record("/tree/src/lua/LuaObject.cpp;_ZL5Sweepv", 0)
        self.anon_unrun = record("?Less@?A0x1937BE35@@YA_NHH@Z", 0)
        self.extern_ran = record("main", 3, [("/tree/src/lua/LuaObject.cpp;_ZL5Sweepv", 5)])
        self.extern_unrun = record("_Z4Idlev", 0, [("main", 0)])
        self.head = "# IR level Instrumentation Flag\n:ir\n"
        self.text = self.head + self.local_ran + self.local_unrun + self.anon_unrun + self.extern_ran + self.extern_unrun

    def test_local(self):
        out, left_out = rp.leave_out_unrun(self.text, "local", log=quiet)
        self.assertEqual(out, self.head + self.local_ran + self.extern_ran + self.extern_unrun)
        self.assertEqual(left_out, 2)

    def test_all(self):
        out, left_out = rp.leave_out_unrun(self.text, "all", log=quiet)
        self.assertEqual(out, self.head + self.local_ran + self.extern_ran)
        self.assertEqual(left_out, 3)

    def test_lines_that_end_with_a_carriage_return(self):
        out, left_out = rp.leave_out_unrun(self.text.replace("\n", "\r\n"), "all", log=quiet)
        self.assertEqual(out, (self.head + self.local_ran + self.extern_ran).replace("\n", "\r\n"))
        self.assertEqual(left_out, 3)

    def test_a_function_with_one_counter_above_zero_stays(self):
        text = self.head + "main\n# Func Hash:\n1\n# Num Counters:\n3\n# Counter Values:\n0\n0\n1\n\n"
        self.assertEqual(rp.leave_out_unrun(text, "all", log=quiet), (text, 0))


def find_profdata():
    named = os.environ.get("LLVM_PROFDATA")
    if named:
        return named
    for name in ["llvm-profdata"] + ["llvm-profdata-%d" % version for version in range(22, 13, -1)]:
        found = shutil.which(name)
        if found:
            return found
    root = os.environ.get("LLVM_ROOT") or "C:/Program Files/LLVM"
    for exe in ("llvm-profdata.exe", "llvm-profdata"):
        if os.path.isfile(os.path.join(root, "bin", exe)):
            return os.path.join(root, "bin", exe)
    return None


# CI sets this to 1 where the tool must be there, so a runner that lost it fails instead of skipping these tests.
PROFDATA_NEEDED = os.environ.get("SCFA_PGO_TEST_NEEDS_PROFDATA") == "1"


@unittest.skipUnless(find_profdata() or PROFDATA_NEEDED, "no llvm-profdata on this machine")
class RemapProfileFile(unittest.TestCase):
    """The whole path through llvm-profdata: a stored profile in, a profile with this tree's names out."""

    def setUp(self):
        self.profdata = find_profdata()
        self.assertIsNotNone(self.profdata, "SCFA_PGO_TEST_NEEDS_PROFDATA=1 and no llvm-profdata was found")

    def test_names_move_and_counts_stay(self):
        profdata = self.profdata
        with tempfile.TemporaryDirectory() as tmp:
            tree = os.path.join(tmp, "tree")
            os.makedirs(os.path.join(tree, "src", "lua"))
            open(os.path.join(tree, "src", "lua", "LuaObject.cpp"), "w").close()
            local = "/rec/tree/src/lua/LuaObject.cpp;_ZL4Markv"
            text = ":ir\n" + record(local, 7) + record("main", 3, [(local, 5)])
            stored, fitted = os.path.join(tmp, "stored.proftext"), os.path.join(tmp, "out", "fitted.profdata")
            with open(stored, "w", newline="\n") as f:
                f.write(text)
            self.assertEqual(rp.main(["--profdata", profdata, "--in", stored, "--out", fitted, "--source-dir", tree + os.sep]), 0)
            shown = subprocess.run([profdata, "show", "--all-functions", "--counts", "--ic-targets", fitted],
                                   check=True, capture_output=True, text=True).stdout
            new = tree.replace("\\", "/") + "/src/lua/LuaObject.cpp;_ZL4Markv"
            self.assertIn("  %s:\n" % new, shown)
            self.assertRegex(shown, re.escape(new) + r",\s*5\b")
            self.assertNotIn("/rec/tree", shown)
            self.assertIn("Total functions: 2", shown)
            self.assertIn("Maximum function count: 7", shown)
            self.assertEqual(sorted(os.listdir(os.path.dirname(fitted))), ["fitted.profdata"])

    def test_unrun_functions_left_out(self):
        profdata = self.profdata
        with tempfile.TemporaryDirectory() as tmp:
            tree = os.path.join(tmp, "tree")
            os.makedirs(os.path.join(tree, "src", "lua"))
            open(os.path.join(tree, "src", "lua", "LuaObject.cpp"), "w").close()
            text = ":ir\n" + record("/rec/tree/src/lua/LuaObject.cpp;_ZL4Markv", 7) + \
                record("/rec/tree/src/lua/LuaObject.cpp;_ZL5Sweepv", 0) + record("main", 3) + record("_Z4Idlev", 0)
            stored = os.path.join(tmp, "stored.proftext")
            with open(stored, "w", newline="\n") as f:
                f.write(text)
            for unrun, functions in (("cold", 4), ("local", 3), ("all", 2)):
                fitted = os.path.join(tmp, unrun + ".profdata")
                self.assertEqual(rp.main(["--profdata", profdata, "--in", stored, "--out", fitted, "--source-dir", tree,
                                          "--unrun", unrun]), 0)
                shown = subprocess.run([profdata, "show", "--all-functions", fitted], check=True, capture_output=True,
                                       text=True).stdout
                self.assertIn("Total functions: %d" % functions, shown)
                self.assertIn("_ZL4Markv", shown)
                self.assertEqual("_ZL5Sweepv" in shown, unrun == "cold")
                self.assertEqual("_Z4Idlev" in shown, unrun != "all")

    def test_tree_without_the_recorded_files(self):
        profdata = self.profdata
        with tempfile.TemporaryDirectory() as tmp:
            stored, fitted = os.path.join(tmp, "stored.proftext"), os.path.join(tmp, "fitted.profdata")
            with open(stored, "w", newline="\n") as f:
                f.write(":ir\n" + record("/rec/tree/src/lua/LuaObject.cpp;_ZL4Markv"))
            self.assertEqual(rp.main(["--profdata", profdata, "--in", stored, "--out", fitted, "--source-dir", tmp]), 3)
            self.assertFalse(os.path.exists(fitted))

    def test_profile_that_cannot_be_read(self):
        profdata = self.profdata
        with tempfile.TemporaryDirectory() as tmp:
            fitted = os.path.join(tmp, "fitted.profdata")
            self.assertEqual(rp.main(["--profdata", profdata, "--in", os.path.join(tmp, "none.profdata"), "--out", fitted, "--source-dir", tmp]), 2)
            self.assertFalse(os.path.exists(fitted))


if __name__ == "__main__":
    unittest.main()
