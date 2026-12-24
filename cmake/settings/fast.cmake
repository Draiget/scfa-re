# Fast: what makes a game fast without another result. What is possible is on for each system and processor. A system that
# goes without has a fact for its reason, with the place where it was seen: a page, or a file of this repository. docs/reference/SWITCHES.md, "What a released game is built with", has the
# measurements. The form of a row is explained in docs/development/BUILDING.md, "Settings".

# ---- Which stored profile a system takes: files in cmake/pgo, recorded with `scfa profile` ----
# A row of cmake/settings/processors.cmake can name one of its own. A file that is not there yet: the build goes without
# and says so, and cmake/settings/released.cmake decides whether people get it.
scfa_stored_profile(
  WINDOWS headless-windows-x64.profdata
  LINUX headless-linux-x64.profdata
  MACOS headless-macos-arm64.profdata
  ANDROID headless-macos-arm64.profdata # the same processor family and the same software x87
  ANDROID+X64 "-- only emulators run it (cmake/settings/processors.cmake)"
  # Microsoft writes the size of a pointer into the name of a function: 1,048 of the 10,652 in the profile have the same
  # name in a 32-bit build, with 3.7 % of the counts. Nobody recorded one of its own yet.
  WINDOWS+X86 "-- the 64-bit profile does not know its functions (https://learn.microsoft.com/cpp/build/reference/decorated-names)")

# ---- The compiler ----

scfa_setting(optimize compile "the compiler optimizes for speed" FOR everything WHEN OPTIMIZED
  WINDOWS /O2 # -O3 for clang-cl
  LINUX -O3
  MACOS -O3
  ANDROID -O3)

scfa_setting(inline compile "any function may be inlined, not only those that ask for it" FOR everything WHEN OPTIMIZED
  WINDOWS /Ob2
  LINUX "-- part of -O3 (https://clang.llvm.org/docs/ClangCommandLineReference.html#optimization-level)"
  MACOS "-- part of -O3 (https://clang.llvm.org/docs/ClangCommandLineReference.html#optimization-level)"
  ANDROID "-- part of -O3 (https://clang.llvm.org/docs/ClangCommandLineReference.html#optimization-level)")

scfa_setting(no-assert compile "no assert" FOR everything WHEN OPTIMIZED
  WINDOWS /DNDEBUG
  LINUX -DNDEBUG
  MACOS -DNDEBUG
  ANDROID -DNDEBUG)

scfa_setting(function-sections compile "each function apart, so that the linker drops what nobody calls" FOR engine
  WINDOWS /Gy
  LINUX -ffunction-sections
  MACOS -ffunction-sections
  ANDROID -ffunction-sections)

scfa_setting(data-sections compile "each variable apart, for the same reason" FOR engine
  WINDOWS /Gw
  LINUX -fdata-sections
  MACOS -fdata-sections
  ANDROID -fdata-sections)

# ---- The profile of recorded games ----

scfa_setting(profile compile "optimized for what recorded games ran" FOR everything WHEN PROFILE
  WINDOWS -fprofile-use=<profile>
  LINUX -fprofile-use=<profile>
  MACOS -fprofile-use=<profile>
  ANDROID -fprofile-use=<profile>)

# GUARDED(speed): a function that only its own file sees is found in the profile without the folder of that file.
#   Why, evidence, guard: cmake/ScfaPgoNames.cmake
scfa_setting(profile-names compile "a profile fits every checkout" FOR everything WHEN PROFILE_NAMES
  WINDOWS "-mllvm -static-func-full-module-prefix=false"
  LINUX "-mllvm -static-func-full-module-prefix=false"
  MACOS "-mllvm -static-func-full-module-prefix=false"
  ANDROID "-mllvm -static-func-full-module-prefix=false")

scfa_setting(profile-of-another-library compile "names of Apple's C++ library are found as the NDK writes them"
  FOR everything WHEN PROFILE PROFILE_OF_APPLE
  WINDOWS "-- it has a profile of its own (cmake/pgo/headless-windows-x64.profdata)"
  LINUX "-- it has a profile of its own (cmake/pgo/headless-linux-x64.profdata)"
  MACOS "-- the profile is its own (cmake/pgo)"
  ANDROID -fprofile-remapping-file=<profile-names>)

scfa_setting(profile-quiet compile "code that changed since the recording is no fault" FOR everything WHEN PROFILE
  WINDOWS -Wno-profile-instr-unprofiled -Wno-profile-instr-out-of-date -Wno-backend-plugin
  LINUX -Wno-profile-instr-unprofiled -Wno-profile-instr-out-of-date -Wno-backend-plugin
  MACOS -Wno-profile-instr-unprofiled -Wno-profile-instr-out-of-date -Wno-backend-plugin
  ANDROID -Wno-profile-instr-unprofiled -Wno-profile-instr-out-of-date -Wno-backend-plugin)

scfa_setting(cold-code compile "code that no recorded game ran stands apart from the hot code" FOR everything WHEN PROFILE
  WINDOWS "-- the compiler does it for ELF programs only (https://clang.llvm.org/docs/ClangCommandLineReference.html#cmdoption-clang-fsplit-machine-functions)"
  LINUX -fsplit-machine-functions
  MACOS "-- the compiler does it for ELF programs only (https://clang.llvm.org/docs/ClangCommandLineReference.html#cmdoption-clang-fsplit-machine-functions)"
  ANDROID -fsplit-machine-functions)
scfa_setting(cold-code-link link "the same, for what is compiled in the linker" FOR everything WHEN PROFILE THINLTO
  WINDOWS "-- the compiler does it for ELF programs only (https://clang.llvm.org/docs/ClangCommandLineReference.html#cmdoption-clang-fsplit-machine-functions)"
  LINUX -fsplit-machine-functions
  MACOS "-- the compiler does it for ELF programs only (https://clang.llvm.org/docs/ClangCommandLineReference.html#cmdoption-clang-fsplit-machine-functions)"
  ANDROID -fsplit-machine-functions)

# The second option changes no byte of an object. ccache takes its value for the place of the counts, in place of the build
# folder (https://github.com/ccache/ccache/blob/v4.14.4/src/ccache/ccache.cpp#L2599-L2618): without it no other checkout
# finds an object.
scfa_setting(record compile "counts what the code does, for a new profile" FOR everything WHEN PROFILE_COUNTS
  WINDOWS -fprofile-generate -fcoverage-compilation-dir=.
  LINUX -fprofile-generate -fcoverage-compilation-dir=.
  MACOS -fprofile-generate -fcoverage-compilation-dir=.
  ANDROID -fprofile-generate -fcoverage-compilation-dir=.)
scfa_setting(record-link link "the same" FOR everything WHEN PROFILE_COUNTS
  WINDOWS /INCLUDE:__llvm_profile_runtime
  LINUX -fprofile-generate
  MACOS -fprofile-generate
  ANDROID -fprofile-generate)

# ---- Across files, in the linker ----

scfa_setting(thinlto compile "optimized across files" FOR everything WHEN THINLTO
  WINDOWS -flto=thin
  LINUX -flto=thin
  MACOS -flto=thin
  ANDROID -flto=thin)
scfa_setting(thinlto-link link "the same" FOR everything WHEN THINLTO
  WINDOWS "-- lld-link sees it in the objects (https://clang.llvm.org/docs/ThinLTO.html)"
  LINUX -flto=thin
  MACOS -flto=thin
  ANDROID -flto=thin)
# Without ThinLTO too: Apple's linker does a part of its work only when it is told so, by its manual (-O).
scfa_setting(optimize-link link "the linker optimizes as much as the compiler" FOR everything WHEN OPTIMIZED
  WINDOWS /opt:lldlto=3
  LINUX -O3
  MACOS -O3
  ANDROID -O3)

# GUARDED(behaviour): a class of the engine that shares an interface with a dynamic library is seen as shared.
#   Why: else the engine's implementation is taken for the only one, and a call to the library's object runs it.
#   Evidence: tried with clang 21: without the mark the library's object got the engine's function.
#   Guard: https://github.com/Draiget/scfa-re/blob/master/tests/launch/OptimizeRules.cpp
#   To change it: an interface with __declspec(uuid), so each of COM, is seen as shared on Windows, and so are the
#     classes of std. Mark another one [[clang::lto_visibility_public]].
scfa_setting(direct-calls compile "a virtual call with one target in the program is a direct one, and can be inlined"
  FOR everything WHEN THINLTO VTABLES
  WINDOWS -fwhole-program-vtables
  LINUX -fwhole-program-vtables
  MACOS -fwhole-program-vtables
  ANDROID -fwhole-program-vtables)
scfa_setting(direct-calls-link link "the same" FOR everything WHEN THINLTO VTABLES
  WINDOWS "-- lld-link sees it in the objects (https://clang.llvm.org/docs/ThinLTO.html)"
  LINUX -fwhole-program-vtables
  MACOS -fwhole-program-vtables
  ANDROID -fwhole-program-vtables)
# GUARDED(sim-parity): no object is split into two parts for the linker.
#   Why: a file with a class table and no name that other files see can't be split. The linker makes one object of all such
#     files and puts it before the others, so their static initializers run first, those of the client before those of the
#     simulation. The registrations then have another order than on a system without the split, and the client can ask for
#     a type that is not there yet: https://github.com/Draiget/scfa-re/blob/master/cmake/ScfaPosixClient.cmake
#   Evidence: with split objects each configure for Android stops at the look named here. A virtual call becomes a direct one
#     without the split as well.
#   Guard: https://github.com/Draiget/scfa-re/blob/master/cmake/ScfaTrySettings.cmake looks at both in each configure,
#     and https://github.com/Draiget/scfa-re/blob/master/cmake/ScfaStartOrder.cmake at the order of each program.
#   To change it: every object needs the same form, or the linker refuses to mix them.
scfa_setting(split-units compile "static initializers run in the order of the link" FOR everything
  WHEN THINLTO VTABLES
  WINDOWS -fno-split-lto-unit
  LINUX -fno-split-lto-unit
  MACOS -fno-split-lto-unit
  ANDROID -fno-split-lto-unit)
# The programs link everything statically, and what a library exports, as Android's client does, says so itself.
scfa_setting(hidden compile "no library adds a class to the program, unless it is exported" FOR everything
  WHEN THINLTO VTABLES
  WINDOWS "-- a class is hidden there unless it is exported (https://clang.llvm.org/docs/LTOVisibility.html)"
  LINUX -fvisibility=hidden
  MACOS -fvisibility=hidden
  ANDROID -fvisibility=hidden)

# ---- The linker ----

# Some code names a function that no program has, and links only because nobody calls that code either: so every build does
# it, except a Debug build on Windows.
scfa_setting(drop-unused link "code that nobody calls is dropped" FOR everything
  WINDOWS "-- the next row, a Debug build links with /INCREMENTAL, which excludes it (https://github.com/llvm/llvm-project/blob/main/lld/COFF/Driver.cpp)"
  LINUX -Wl,--gc-sections
  MACOS -Wl,-dead_strip
  ANDROID -Wl,--gc-sections)
scfa_setting(drop-unused-release link "the same, for Windows" FOR everything WHEN OPTIMIZED UNLESS LINE_COUNTS
  WINDOWS /OPT:REF
  LINUX "-- the row before does it (cmake/settings/fast.cmake)"
  MACOS "-- the row before does it (cmake/settings/fast.cmake)"
  ANDROID "-- the row before does it (cmake/settings/fast.cmake)")

# Windows folds every pair of equal functions, as the shipped game did; lld's safe way leaves out those whose address the
# program looks at.
scfa_setting(fold-equal link "equal functions are one" FOR everything WHEN OPTIMIZED UNLESS CALL_HASH LINE_COUNTS
  WINDOWS /OPT:ICF
  LINUX -Wl,--icf=safe
  LINUX+RECORD "-- it warns about LLVM 18's library that writes the counts, stripped like the C++ one, and a warning stops the link (cmake/ScfaLinuxLibcxx.cmake)"
  MACOS "-- Apple's linker does it by itself (https://keith.github.io/xcode-man-pages/ld.1.html#no_deduplicate)"
  ANDROID -Wl,--icf=safe)
