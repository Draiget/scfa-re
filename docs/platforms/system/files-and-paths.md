# Files and paths

> A file is found, and a folder listed, as on Windows.

## Standard

- **Use:** the engine's own file functions.
- **Never:** `open`, `std::filesystem` or a list of files as the system gives it, for the files of the game, of a map or of a mod.
- **Why:** Linux and Android take the case of a name seriously, and only NTFS sorts a folder. The order in which files are read decides which of two wins.
- **Check:** [`platforms.py check`](../../../tools/docs/platforms.py) refuses a new list of files as the system gives it without a mark. Nothing refuses `open`. The setting `res_EnumOrderFuzz` shuffles each list, to find code that relies on the order.

<!-- Below: made by tools/docs/platforms.py from the marks in the code. Change a mark and run `render`, don't edit. -->

## Places

### Case of a name

A file is found whatever the case of its name.

| | |
|---|---|
| **Place** | [`Win32Shim.cpp`](../../../src/platform/posix/Win32Shim.cpp) |
| **Differs** | Windows and most Macs ignore the case, Linux and Android do not. |
| **Right** | the file that Windows finds. |
| **Use** | the engine's file functions, which come here. |
| **Never** | open or std::filesystem with a name out of a script or a map. |
| **Test** | [`VfsMixedCase.ListsEveryFileOfTheMod`](../../../tests/linux/VfsMixedCaseTests.cpp). GitHub runs it on Linux x64, macOS ARM64 |

### Open a file

Fopen takes the name as text, and Windows reads that text in the code page of the system.

| | |
|---|---|
| **Place** | [`OpenFile.h`](../../../src/platform/OpenFile.h) |
| **Simulation** | it cannot reach it |
| **Differs** | a code page has the letters of a few languages; Linux, macOS and Android take the name as it is. |
| **Right** | every path that the system has can be opened. |
| **Use** | platform::OpenFile, OpenSharedFile and OpenScratchFile, with a std::filesystem::path. |
| **Never** | fopen or fopen\_s with path.string(), which throws for a letter that the code page lacks. |
| **Test** | [`PlatformOpenFile.OpensANameWithLettersOfSeveralLanguages`](../../../tests/platform/OpenFileTests.cpp). GitHub runs it on Linux x64, Android x64, ARM64 with Android's C library, Windows x64, macOS ARM64 |

### Order of a folder

The files of a folder come in one order.

| | |
|---|---|
| **Place** | [`String.cpp`](../../../src/scfa/core/containers/String.cpp) |
| **Differs** | NTFS sorts them without regard to case, other file systems give them in any order. |
| **Right** | that of NTFS. |
| **Use** | scfa::STR\_FileNameOrderLess on each list of files. |
| **Never** | a list of files as the system gives it. |
| **Test** | [`ScfaString.FileNameOrderIsCaseInsensitiveWithACaseTieBreak`](../../../tests/containers/ScfaStringTests.cpp). GitHub runs it on Linux x64, macOS ARM64 |

## Gaps

None known.
