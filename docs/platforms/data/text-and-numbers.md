# Text and numbers

> A number and its text become each other in the same way everywhere.

## Standard

- **Use:** [`NumberText.h`](../../../src/platform/NumberText.h): `ReadFloat`, `ReadInt`, `ReadUnsigned` and `NumberText`, or `ReadNumber` and `WriteNumber` for the numbers of scripts; `strcmp` for the order of two texts; `scfa::STR_CompareNoCase` for texts without regard to case.
- **Never:** `atof`, `strtod`, `atoi`, `strtol`, `std::stoi` or `sscanf`; `snprintf` with a number that a script reads; `setlocale`, `strcoll`.
- **Why:** the text of a NaN, the decimal point and the order of letters are the library's and the locale's. A `long` has 32 bits on Windows and 64 elsewhere, so `atoi("5000000000")` is 2147483647 there and 705032704 on Linux.
- **Check:** `python tools/docs/platforms.py check` refuses each of these functions but `snprintf` in the simulation's files, the lobby's and the reflected types', and a new one in the programs around the simulation.

<!-- Below: made by tools/docs/platforms.py from the marks in the code. Change a mark and run `render`, don't edit. -->

## Places

### Locale

The locale of the program is the C locale.

| | |
|---|---|
| **Place** | [`LuaObjectIoLib.inl`](../../../src/lua/LuaObjectIoLib.inl) |
| **Differs** | each system has its own locales and names for them. The one that is set decides the decimal point of every number and the order of letters, in the simulation too. |
| **Right** | the C locale, in which every program starts. |
| **Use** | platform::SetUpSimulationThread for a new thread that loads or computes for the simulation. |
| **Never** | setlocale; strcoll, which follows it. |
| **Test** | [`LuaBaseLibOsio.TheLocaleStaysThatOfC`](../../../tests/lua/LuaBaseLibTests.cpp), [`NumberText.AThreadOfTheSimulationHasTheCLocale`](../../../tests/platform/NumberTextTests.cpp). GitHub runs `LuaBaseLibOsio.TheLocaleStaysThatOfC` on Linux x64, Android x64, ARM64 with Android's C library, macOS ARM64; `NumberText.AThreadOfTheSimulationHasTheCLocale` on Linux x64, Android x64, ARM64 with Android's C library, Windows x64, macOS ARM64 |

### Nan in a text

A NaN reads and prints as on Windows.

| | |
|---|---|
| **Place** | [`NumberText.h`](../../../src/platform/NumberText.h) |
| **Differs** | Windows writes -nan(ind) where Linux writes -nan, and reads more spellings. |
| **Right** | Windows' text and value. |
| **Use** | platform::WriteNumber and ReadNumber for a script's numbers, NumberText and ReadFloat for the engine's own |
| **Never** | snprintf with %g for a number of a script; atof, strtod, strtof or sscanf. |
| **Test** | [`LuaNanSign.TextAndBytesOfANumberAreThoseOfAPc`](../../../tests/lua/LuaNanSignTests.cpp), [`NumberText.ANaNIsReadAsOnWindows`](../../../tests/platform/NumberTextTests.cpp). GitHub runs `LuaNanSign.TextAndBytesOfANumberAreThoseOfAPc` on Linux x64, Android x64, ARM64 with Android's C library, macOS ARM64; `NumberText.ANaNIsReadAsOnWindows` on Linux x64, Android x64, ARM64 with Android's C library, Windows x64, macOS ARM64 |

### Whole number in a text

A whole number in a text has 32 bits, and one outside them becomes the nearest.

| | |
|---|---|
| **Place** | [`NumberText.h`](../../../src/platform/NumberText.h) |
| **Differs** | atoi, strtol and strtoul read into a long, which has 64 bits on Linux, macOS and Android. |
| **Right** | Windows' 32 bits: 5000000000 is 2147483647, and "-1" without a sign is 4294967295. |
| **Use** | platform::ReadInt, platform::ReadUnsigned |
| **Never** | atoi, atol, strtol, strtoul, std::stoi or std::stoul; strtoll, atoll and std::from\_chars have one size everywhere. |
| **Test** | [`NumberText.AWholeNumberHas32Bits`](../../../tests/platform/NumberTextTests.cpp). GitHub runs it on Linux x64, Android x64, ARM64 with Android's C library, Windows x64, macOS ARM64 |

## Gaps

None known.
