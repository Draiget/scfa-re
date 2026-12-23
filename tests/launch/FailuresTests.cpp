// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Added in our engine implementation: what the short output of scfa-re says after a failure
// (cmake/launch/failures.cmake), for the logs in tests/launch/logs. The program prints it; nothing writes a file.
#include "Rules.h"

namespace
{
  /** What cmake/launch/failures.cmake prints for tests/launch/logs/`log`. */
  std::string Failures(
    const std::string& log
  )
  {
    const std::string source = rules::kSource.generic_string();
    return rules::Prints(
      "\"-DLOG=" + source + "/tests/launch/logs/" + log + "\" -P \"" + source + "/cmake/launch/failures.cmake\""
    );
  }
} // namespace

// Without the command lines and the warnings. Army.cpp stops at the same line of the header as Unit.cpp.
TEST(
  Failures,
  OfABuildAreWhatTheCompilerSaid
)
{
  EXPECT_EQ(Failures("build.txt"), R"text(FAILED: CMakeFiles/scfa_sim.dir/src/moho/unit/Unit.cpp.o
In file included from src/moho/unit/Unit.cpp:3:
src/moho/unit/Unit.h:7:9: error: unknown type name 'Strng'; did you mean 'String'?
    7 |   const Strng names[2] = {"a\\b", "c"};
      |         ^~~~~
1 error generated.

FAILED: scfa_lua_tests
Undefined symbols for architecture arm64:
  "operator new[](unsigned long)", referenced from:
      _main in main.o
clang++: error: linker command failed with exit code 1 (use -v to see invocation)

1 more failed at an error that stands above.
)text");
}

// Of a program with a failed test only that one, of a crash the test it came in, and everything of a program that
// failed though its tests passed: there a sanitizer has spoken. A skipped test did not fail.
TEST(
  Failures,
  OfTestsAreTheOutputOfThoseThatFailed
)
{
  EXPECT_EQ(Failures("tests.txt"), R"text(FAILED: test lobby (Failed)
[ RUN      ] Lobby.Leaves
tests/lobby/LobbyTests.cpp:12: Failure
Value of: left
  Actual: false
Expected: true
[  FAILED  ] Lobby.Leaves (1 ms)
[  FAILED  ] 1 test, listed below:
[  FAILED  ] Lobby.Leaves

FAILED: test online (Exception: SegFault)
[ RUN      ] Online.Receives
received 3 bytes

FAILED: test remote_wire (Failed)
WARNING: ThreadSanitizer: data race (pid=1)
  Write of size 1 at 0x000104 by thread T1: src/net/Wire.cpp:8

1 more failed:
  test math_dump (Not Run)
)text");
}

// Each way in which ctest writes the end of a program that did not pass, on each system: with the seconds right behind
// the word from 100 on, and on Windows with the code of an abort on a line of its own.
TEST(
  Failures,
  NameEveryWayInWhichAProgramEnds
)
{
  EXPECT_EQ(Failures("endings.txt"), R"text(FAILED: test segfault (Exception: SegFault)
[ RUN      ] Links.Open

FAILED: test abort_windows (Exit code 0xc0000409)
[ RUN      ] Links.Close

FAILED: test abort_windows_late (Exit code 0xc0000374)
[ RUN      ] Links.Send

4 more failed:
  test abort (Subprocess aborted)
  test bus (Bus error)
  test illegal (Exception: Illegal)
  test timeout (Timeout)
)text");
}
