# Lua `GetPreference` Main-Thread Bottleneck (`profile.profiles.1.options`)

## Summary

During client-server profiling (1,000 UEF T1 tanks `uel0201` vs 150 Cybran T3 gunships `xra0305`, gunships selected in UI, ~180 FPS), `GetPreference` consumed **~22–23% of total `UI::FrameWindows` time** and **~15–17% of total `AppFrame` time** on the main thread.

Temporary call-frequency instrumentation in `moho::cfunc_GetPreferenceL` (`[GetPrefDiag]`) showed that **96% of all `GetPreference` calls** come from repeatedly fetching the current profile number and deep-copying the entire `profile.profiles.<id>.options` table across Lua states every frame while units are selected.

## Measured Impact (Tracy Live Captures)

| Capture | Duration | Selected Units | `GetPreference` Total | Calls | Avg / Call | `UI::FrameWindows` Total |
|---|---:|---|---:|---:|---:|---:|
| `live_scrcopy` (auto-scenario) | 16.46 s | None | `0.06 ms` | `34` | `0.002 ms` | `769.11 ms` |
| `live_user_final` (before `SCR_Copy` opt) | 18.02 s | 150 `xra0305` | **`430.75 ms`** | `8,423` | `0.051 ms` | `1,437.56 ms` |
| `live_user_scrcopy` (after `SCR_Copy` opt) | 20.53 s | 150 `xra0305` | **`478.86 ms`** | `11,780` | `0.041 ms` | `1,904.45 ms` |
| `live_user_rmb` (with RMB opt) | 19.32 s | 150 `xra0305` | **`436.81 ms`** | `9,319` | `0.047 ms` | `1,441.91 ms` |

Without selected units, `GetPreference` is negligible (`34` calls / `0.06 ms` over 16.46 s). With 150 units selected, it jumps to **~470–570 calls/sec** (~2.6–3.2 calls per frame).

## Exact Hot Keys (`[GetPrefDiag]`)

Captured from `perf_cs_scenario.log` while 150 `xra0305` gunships were selected:

```text
info: [GetPrefDiag] total=2000 profile.current(t=3)=745  profile.profiles.1.options(t=5)=538  profile(t=5)=89 profile.profiles.1.UserKeyActions(t=5)=82
info: [GetPrefDiag] total=4000 profile.current(t=3)=1729 profile.profiles.1.options(t=5)=1514 profile(t=5)=89 profile.profiles.1.UserKeyActions(t=5)=82
info: [GetPrefDiag] total=6000 profile.current(t=3)=2812 profile.profiles.1.options(t=5)=2429 profile(t=5)=89 profile.profiles.1.UserKeyActions(t=5)=82
```

- `t=3` = `LUA_TNUMBER` (`profile.current`)
- `t=5` = `LUA_TTABLE` (`profile.profiles.1.options`)

Between call 2,000 and call 6,000 (4,000 calls during active selection):
- `profile.current`: **2,067 calls** (`51.7%`)
- `profile.profiles.1.options`: **1,891 calls** (`47.3%`)
- Everything else combined: **42 calls** (`1.0%`)

This exact 1:1 pairing matches `Prefs.GetFromCurrentProfile('options')` in `lua/user/prefs.lua`:

```lua
function GetFromCurrentProfile(fieldName)
    local current = GetPreference('profile.current')
    return GetPreference('profile.profiles.' .. current .. '.' .. fieldName)
end
```

## Root Cause

Because the preferences table lives on a dedicated Lua state (`l_G`), every `GetPreference('profile.profiles.1.options')` call must deep-copy the entire options table into the caller's UI Lua state via `SCR_Copy`.

In FAF's UI Lua, most modules already cache `options` once at module scope:
- `lua/ui/game/unitview.lua:20`
- `lua/ui/game/unitviewDetail.lua:8`
- `lua/ui/game/economy.lua:33`
- `lua/ui/game/construction.lua:29`
- `lua/ui/game/avatars.lua:22`
- `lua/ui/game/reclaim.lua:8`

However, `lua/ui/game/orders.lua:1268` calls `Prefs.GetFromCurrentProfile('options')` inside the hot order-panel update path just to read a single boolean:

```lua
if Prefs.GetFromCurrentProfile('options').show_hotkeylabels and orderKeys[orderInfo.helpText] then
```

*(Any UI mod calling `Prefs.GetFromCurrentProfile('options')` inside an `OnFrame` or selection-refresh hook will trigger the same deep-copy cost.)*

## Recommended Fix (FAF Lua)

Cache `options` at module scope in `lua/ui/game/orders.lua`, matching the rest of `lua/ui/game/`:

```lua
local options = Prefs.GetFromCurrentProfile('options')
```

And at line 1268:

```lua
if options.show_hotkeylabels and orderKeys[orderInfo.helpText] then
```

*(If live updates when toggling `show_hotkeylabels` without restarting UI are desired, update the cached local when the option changes or use an existing options-change callback.)*

## Why Not Cache Inside the C++ Engine?

`GetPreference(key)` returns a fresh copy in vanilla Forged Alliance. Returning a shared mutable Lua table from `cfunc_GetPreferenceL` would allow any Lua caller that mutates the returned table (`local t = GetPreference(k); t.x = 1; SetPreference(k, t)`) to silently corrupt the cached value seen by subsequent callers.

On the engine side, `SCR_Copy` / `CopyTableEntries` (`src/moho/lua/CScrLuaObjectFactory.cpp`) was optimized to pre-size tables (`luaH_new(L, src->sizearray, src->lsizenode)`), insert directly via `luaH_set`, and reuse `TString::len`, reducing the per-call copy cost from `0.051 ms` to `0.041 ms` (`-19.6%`). Eliminating the remaining ~430–480 ms per ~20 s requires fixing the per-frame Lua caller(s).
