# Text and numbers

> A number and its text become each other in the same way everywhere.

## Standard

- **Use:** [`LuaNumberText.h`](../../../src/lua/LuaNumberText.h) for the numbers of scripts; `scfa::STR_CompareNoCase` for texts without regard to case.
- **Never:** `snprintf`, `strtod` or `atof` with a number that the simulation reads again; `setlocale`.
- **Why:** the text of a NaN, the decimal point and the order of letters are the library's and the locale's.
- **Check:** nothing refuses the raw form yet: [#1087](https://github.com/Draiget/scfa-re/issues/1087).

<!-- Below: made by tools/docs/platforms.py from the marks in the code. Change a mark and run `render`, don't edit. -->

## Places

### Nan in a text

A NaN reads and prints as on Windows.

| | |
|---|---|
| **Place** | [`LuaNumberText.h`](../../../src/lua/LuaNumberText.h) |
| **Differs** | Windows writes -nan(ind) where Linux writes -nan, and reads more spellings. |
| **Right** | Windows' text and value. |
| **Use** | lua::FormatNumberLikeWindowsCrt, lua::ParseNumberLikeWindowsCrt |
| **Never** | snprintf with %g, or strtod, for a number of a script. |
| **Test** | [`LuaNanSign.TextAndBytesOfANumberAreThoseOfAPc`](../../../tests/lua/LuaNanSignTests.cpp). GitHub runs it on Linux x64, Android x64, ARM64 with Android's C library, macOS ARM64 |

## Gaps

### Order of two texts

Scripts compare texts by the C locale.

| | |
|---|---|
| **Place** | [`LuaObjectVm.inl`](../../../src/lua/LuaObjectVm.inl) |
| **Differs** | strcoll follows the locale of the process, and each system has its own. Nothing in src sets one, but a script could with os.setlocale. |
| **Right** | the order of the bytes, as in the C locale. |
| **Use** | the locale in which every program starts. |
| **Never** | setlocale, in the engine or in a script. |
| **Gap** | [#1087](https://github.com/Draiget/scfa-re/issues/1087) |

### Text that becomes a number

The simulation reads a number from a text with atof.

| | |
|---|---|
| **Place** | [`CArmyStats.cpp`](../../../src/moho/sim/CArmyStats.cpp), [`LuaObjectClasses.inl`](../../../src/lua/LuaObjectClasses.inl), [`CConCommand.cpp`](../../../src/moho/console/CConCommand.cpp), [`EffectLuaStartupRegistrations.cpp`](../../../src/moho/effects/rendering/EffectLuaStartupRegistrations.cpp), [`StatItem.cpp`](../../../src/moho/misc/StatItem.cpp), [`CSimConVarInstanceBase.cpp`](../../../src/moho/sim/CSimConVarInstanceBase.cpp), [`CSimConVarInstanceBase.h`](../../../src/moho/sim/CSimConVarInstanceBase.h), [`SimDebugQueries.inl`](../../../src/moho/sim/SimDebugQueries.inl), [`SimEntities.inl`](../../../src/moho/sim/SimEntities.inl), [`UnitCollision.inl`](../../../src/moho/unit/core/UnitCollision.inl), [`RFloatType.cpp`](../../../src/scfa/core/reflection/RFloatType.cpp) |
| **Differs** | the spellings of a NaN that a library knows, and the decimal point of its locale. |
| **Right** | what Windows reads in the C locale. |
| **Use** | lua::ParseNumberLikeWindowsCrt |
| **Never** | std::atof or std::strtof in one more place. |
| **Gap** | [#1087](https://github.com/Draiget/scfa-re/issues/1087) |
