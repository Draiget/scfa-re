<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua: `FafLibrary_` functions

32 functions this engine adds or changes. [All of them](../lua-added.md) · [the reference](../README.md)

## FafLibrary_Api

```lua
number FafLibrary_Api( path, query )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Reads FAF's API (/data/... or /me); FafLibrary_Job(id).data has it.

**Arguments**

1. **path**
2. **query**

**Returns**

1. `number`

## FafLibrary_DeleteReview

```lua
number, string FafLibrary_DeleteReview( {kind=, review=} )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Takes the player's review off FAF.

**Arguments**

1. `table` **options** with the fields `kind`, `review`

**Returns**

1. `number`
2. `string`

## FafLibrary_DownloadReplay

```lua
number FafLibrary_DownloadReplay( gameId, name )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Downloads that game's replay; FafLibrary_Job(id) follows it.

**Arguments**

1. **gameId**
2. **name**

**Returns**

1. `number`

## FafLibrary_Downloads

```lua
table FafLibrary_Downloads()
```

*Interface · since 2026.12.001 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

The map, mod and replay downloads under way: {kind, name, received, total, waiting, retryIn}.

**Returns**

1. `table`

## FafLibrary_Events

```lua
number FafLibrary_Events()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

FAF's community events catalogue, as the job's data.

**Returns**

1. `number`

## FafLibrary_GenerateMap

```lua
number|nil, string FafLibrary_GenerateMap( {name=} )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Makes a generated map (FAF's map generator) in the maps folder; FafLibrary_Job(id) follows it.

**Arguments**

1. `table` **options** with the fields `name`

**Returns**

1. `number|nil`
2. `string`

## FafLibrary_HasFetchedMod

```lua
bool FafLibrary_HasFetchedMod( uid )
```

*Interface · since next release · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Whether an earlier replay left that mod in the app's cache.

**Arguments**

1. **uid**

**Returns**

1. `bool`

## FafLibrary_InstallMap

```lua
number FafLibrary_InstallMap( {url=, name=, forGame=} )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Downloads a map from FAF's vault into the maps folder, mounted at once.

**Arguments**

1. `table` **options** with the fields `url`, `name`, `forGame`

**Returns**

1. `number`

## FafLibrary_InstallMod

```lua
number FafLibrary_InstallMod( {url=, uid=, name=, forGame=} )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Downloads a mod from FAF's vault and makes it usable at once.

**Arguments**

1. `table` **options** with the fields `url`, `uid`, `name`, `forGame`

**Returns**

1. `number`

## FafLibrary_Job

```lua
table FafLibrary_Job( id )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

A search's or download's state, and its answer once done (then forgotten).

**Arguments**

1. **id**

**Returns**

1. `table`

## FafLibrary_LocalReplays

```lua
table FafLibrary_LocalReplays()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

The replays on this computer: {path, file, source, size, time}.

**Returns**

1. `table`

## FafLibrary_LocalTime

```lua
string FafLibrary_LocalTime( when )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Seconds since 1970 or an ISO time, as this computer's local time.

**Arguments**

1. **when**

**Returns**

1. `string`

## FafLibrary_MapPreview

```lua
string, number FafLibrary_MapPreview( folder )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

A map's small preview from the content server, as Thumbnail.

**Arguments**

1. **folder**

**Returns**

1. `string`
2. `number`

## FafLibrary_ModsFolder

```lua
string FafLibrary_ModsFolder()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

The vault's mods folder on disk.

**Returns**

1. `string`

## FafLibrary_MountThumbnails

```lua
bool FafLibrary_MountThumbnails()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Makes the pictures downloaded since the last call readable.

**Returns**

1. `bool`

## FafLibrary_News

```lua
number FafLibrary_News( {page=, categories=, list=} )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

FAF's news posts or categories; FafLibrary_Job(id).data.

**Arguments**

1. `table` **options** with the fields `page`, `categories`, `list`

**Returns**

1. `number`

## FafLibrary_PrepareReplay

```lua
bool, string FafLibrary_PrepareReplay( path )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

A file LaunchReplaySession plays (a FAF replay decoded).

**Arguments**

1. **path**

**Returns**

1. `bool`
2. `string`

## FafLibrary_Releases

```lua
number FafLibrary_Releases()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

This engine's releases on GitHub, newest first, as the job's data.

**Returns**

1. `number`

## FafLibrary_RemoveMap

```lua
bool, string FafLibrary_RemoveMap( folder )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Takes a vault map out of the game and off the disk.

**Arguments**

1. **folder**

**Returns**

1. `bool`
2. `string`

## FafLibrary_RemoveMod

```lua
bool, string FafLibrary_RemoveMod( folder )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Takes a mod out of the game and off the disk.

**Arguments**

1. **folder**

**Returns**

1. `bool`
2. `string`

## FafLibrary_ReplayInfo

```lua
table, string FafLibrary_ReplayInfo( path )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

What a replay's head says (title, map, players, mods...).

**Arguments**

1. **path**

**Returns**

1. `table`
2. `string`

## FafLibrary_ReplayLength

```lua
number, string FafLibrary_ReplayLength( path )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

The game's length in a replay, in game seconds.

**Arguments**

1. **path**

**Returns**

1. `number`
2. `string`

## FafLibrary_Report

```lua
number, string FafLibrary_Report( {reporter=, player=, text=, game=, time=} )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Sends the player's report of another player to FAF's moderators.

**Arguments**

1. `table` **options** with the fields `reporter`, `player`, `text`, `game`, `time`

**Returns**

1. `number`
2. `string`

## FafLibrary_SaveReview

```lua
number, string FafLibrary_SaveReview( {kind=, subject=, review=, player=, score=, text=} )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Writes the player's review of a map, mod or game to FAF.

**Arguments**

1. `table` **options** with the fields `kind`, `subject`, `review`, `player`, `score`, `text`

**Returns**

1. `number`
2. `string`

## FafLibrary_SearchMods

```lua
number FafLibrary_SearchMods( query )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Searches FAF's mod vault; FafLibrary_Job(id) has the answer.

**Arguments**

1. **query**

**Returns**

1. `number`

## FafLibrary_SearchReplays

```lua
number FafLibrary_SearchReplays( query )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Searches FAF's replay vault; FafLibrary_Job(id) has the answer.

**Arguments**

1. **query**

**Returns**

1. `number`

## FafLibrary_TakeSharedMods

```lua
table FafLibrary_TakeSharedMods()
```

*Interface · since next release · [source](../../../src/moho/app/LauncherLibrary.cpp)*

The UI mods the app took from a computer into the mods folder; their list, nil without any.

**Returns**

1. `table`

## FafLibrary_Thumbnail

```lua
string, number FafLibrary_Thumbnail( url )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

A picture of FAF's content server: its game path, or a download.

**Arguments**

1. **url**

**Returns**

1. `string`
2. `number`

## FafLibrary_Upload

```lua
number, string FafLibrary_Upload( {kind=, folder=, ranked=} )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Uploads a vault map or mod folder to FAF.

**Arguments**

1. `table` **options** with the fields `kind`, `folder`, `ranked`

**Returns**

1. `number`
2. `string`

## FafLibrary_UseFetchedMods

```lua
FafLibrary_UseFetchedMods( uids )
```

*Interface · since next release · [source](../../../src/moho/app/LauncherLibrary.cpp)*

The mods in the app's cache that the replay just launched needs, until it ends.

**Arguments**

1. **uids**

## FafLibrary_UtcDate

```lua
string FafLibrary_UtcDate( daysAgo )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

The UTC date that many days back, as 2026-10-28T00:00:00Z.

**Arguments**

1. **daysAgo**

**Returns**

1. `string`

## FafLibrary_UtcNow

```lua
number FafLibrary_UtcNow()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/LauncherLibrary.cpp)*

Seconds since 1970, UTC.

**Returns**

1. `number`
