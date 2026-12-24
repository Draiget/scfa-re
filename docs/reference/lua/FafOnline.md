<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua: `FafOnline_` functions

49 functions this engine adds or changes. [All of them](../lua-added.md) · [the reference](../README.md)

## FafOnline_Avatar

```lua
string, string FafOnline_Avatar( login )
```

*Interface · since next release · [source](../../../src/moho/app/OnlineLauncher.cpp)*

The address of the picture FAF gave a player and its tip; nothing without.

**Arguments**

1. **login**

**Returns**

1. `string`
2. `string`

## FafOnline_CancelServerRequest

```lua
bool, string FafOnline_CancelServerRequest()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Cancels the player's request for a game on our servers.

**Returns**

1. `bool`
2. `string`

## FafOnline_CancelSignIn

```lua
FafOnline_CancelSignIn()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Stops waiting for the browser's approval.

## FafOnline_Contacts

```lua
table FafOnline_Contacts()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Friends and foes: online ones with login, country, clan and rating, others by id.

**Returns**

1. `table`

## FafOnline_DesktopNotice

```lua
FafOnline_DesktopNotice( title, text )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Show a launcher notification while another application has focus.

**Arguments**

1. **title**
2. **text**

## FafOnline_FeaturedModFiles

```lua
bool, string FafOnline_FeaturedModFiles( mod )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Whether the game can play on that featured mod (with a restart).

**Arguments**

1. **mod**

**Returns**

1. `bool`
2. `string`

## FafOnline_ForgetServerRequest

```lua
FafOnline_ForgetServerRequest()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Drops a finished request once shown.

## FafOnline_GameListReady

```lua
bool FafOnline_GameListReady()
```

*Interface · since next release · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Whether FAF's lobby has supplied the first game list, even an empty one.

**Returns**

1. `bool`

## FafOnline_Games

```lua
table FafOnline_Games()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Open and running games. With open and a revision, returns changed open games or nil and the current revision.

**Returns**

1. `table`

## FafOnline_Host

```lua
bool, string FafOnline_Host(
    {title=, map=, mod=, password=, visibility=, ratingMin=, ratingMax=, enforceRating=}
)
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Hosts a P2P game on FAF.

**Arguments**

1. `table` **options** with the fields `title`, `map`, `mod`, `password`, `visibility`, `ratingMin`, `ratingMax`, `enforceRating`

**Returns**

1. `bool`
2. `string`

## FafOnline_HostedGame

```lua
table FafOnline_HostedGame()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

The game this player hosts (running, status, listed, joining), or nil.

**Returns**

1. `table`

## FafOnline_HostServerGame

```lua
bool, string FafOnline_HostServerGame( {name=, map=, scenario=, seats=, code=, port=} )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Hosts a game on a server this game starts, listed on the master server.

**Arguments**

1. `table` **options** with the fields `name`, `map`, `scenario`, `seats`, `code`, `port`

**Returns**

1. `bool`
2. `string`

## FafOnline_Join

```lua
bool, string FafOnline_Join( uid, [password] )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Asks FAF to join that game; the match starts in this game.

**Arguments**

1. **uid**
2. **password** (optional)

**Returns**

1. `bool`
2. `string`

## FafOnline_JoinServer

```lua
bool, string FafOnline_JoinServer( key, [code] )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Joins a game on our servers or a player's, or says why not.

**Arguments**

1. **key**
2. **code** (optional)

**Returns**

1. `bool`
2. `string`

## FafOnline_LiveReplay

```lua
bool, string FafOnline_LiveReplay( [uid], [checkOnly] )
```

*Interface · since next release · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Check, start, poll or cancel a live replay.

**Arguments**

1. **uid** (optional)
2. **checkOnly** (optional)

**Returns**

1. `bool`
2. `string`

## FafOnline_MatchProblem

```lua
FafOnline_MatchProblem( text )
```

*Interface · since 2026.12.004 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

The match's lobby couldn't start the game: logged, and the launcher shows it.

**Arguments**

1. **text**

## FafOnline_OpenSignInPage

```lua
FafOnline_OpenSignInPage()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Hands FAF's sign-in page to the browser (again).

## FafOnline_Party

```lua
table FafOnline_Party()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

This player's matchmaker party: owner, members, invites.

**Returns**

1. `table`

## FafOnline_PartyAccept

```lua
bool, string FafOnline_PartyAccept( id )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Joins the party of the player who invited this one.

**Arguments**

1. **id**

**Returns**

1. `bool`
2. `string`

## FafOnline_PartyDecline

```lua
bool, string FafOnline_PartyDecline( id )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Forgets a party invite.

**Arguments**

1. **id**

**Returns**

1. `bool`
2. `string`

## FafOnline_PartyInvite

```lua
bool, string FafOnline_PartyInvite( id )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Invites a player into this player's matchmaker party.

**Arguments**

1. **id**

**Returns**

1. `bool`
2. `string`

## FafOnline_PartyKick

```lua
bool, string FafOnline_PartyKick( id )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

The party's owner removes a member.

**Arguments**

1. **id**

**Returns**

1. `bool`
2. `string`

## FafOnline_PartyLeave

```lua
bool, string FafOnline_PartyLeave()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Leaves the matchmaker party.

**Returns**

1. `bool`
2. `string`

## FafOnline_Player

```lua
table FafOnline_Player( login )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

What FAF's lobby said about a player: id, country, clan, avatar, ratings; or nil.

**Arguments**

1. **login**

**Returns**

1. `table`

## FafOnline_Players

```lua
list, number FafOnline_Players( text, limit )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

The players online in FAF's lobby whose login holds the text.

**Arguments**

1. **text**
2. **limit**

**Returns**

1. **list**
2. `number`

## FafOnline_PlayReplayOn

```lua
bool, string FafOnline_PlayReplayOn( init, replay )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Starts the game again on a replay's own game files (FafGameFiles_Prepare's init file), playing the replay; quit this one after.

**Arguments**

1. **init**
2. **replay**

**Returns**

1. `bool`
2. `string`

## FafOnline_Queues

```lua
table FafOnline_Queues()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

FAF's matchmaker queues and this player's search.

**Returns**

1. `table`

## FafOnline_ReplayFilesDone

```lua
bool FafOnline_ReplayFilesDone()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

On a replay's own game files: the replay is over (or there is none), so the game goes back.

**Returns**

1. `bool`

## FafOnline_RequestServerGame

```lua
bool, string FafOnline_RequestServerGame( table )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Asks our control service for a game the player hosts.

**Arguments**

1. `table`

**Returns**

1. `bool`
2. `string`

## FafOnline_RestartGame

```lua
bool, string FafOnline_RestartGame( [check] )
```

*Interface · since next release · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Starts the game again on the files it was started on (options that take effect at a start), or with check only says whether it could; quit this one after.

**Arguments**

1. **check** (optional)

**Returns**

1. `bool`
2. `string`

## FafOnline_RestartOn

```lua
bool, string FafOnline_RestartOn( mod, action )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Starts the game again on that featured mod's files, with the action for the new start; quit this one after.

**Arguments**

1. **mod**
2. **action**

**Returns**

1. `bool`
2. `string`

## FafOnline_RetryLobby

```lua
bool FafOnline_RetryLobby()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Connects to FAF's lobby again now, when the connection failed.

**Returns**

1. `bool`

## FafOnline_ReturnFromReplayFiles

```lua
bool, string FafOnline_ReturnFromReplayFiles()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

On a replay's own game files: starts the game again on the files it was first started on; quit this one after.

**Returns**

1. `bool`
2. `string`

## FafOnline_ReturnInit

```lua
string FafOnline_ReturnInit()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

On a replay's own game files, the init file the game goes back to; else nil.

**Returns**

1. `string`

## FafOnline_Search

```lua
bool, string FafOnline_Search( queue, on )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Starts or stops searching in a matchmaker queue.

**Arguments**

1. **queue**
2. **on**

**Returns**

1. `bool`
2. `string`

## FafOnline_Server

```lua
table FafOnline_Server()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

The FAF server played on (name, title) and the servers there are, each with the account its kept sign-in is for.

**Returns**

1. `table`

## FafOnline_ServerGames

```lua
table FafOnline_ServerGames()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

The games on our servers, from the control services in control-services.txt.

**Returns**

1. `table`

## FafOnline_ServerRequest

```lua
table FafOnline_ServerRequest()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

The player's request for a game on our servers, or nil.

**Returns**

1. `table`

## FafOnline_SetFactions

```lua
bool, string FafOnline_SetFactions( list )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

The factions the matchmaker may give this player.

**Arguments**

1. **list**

**Returns**

1. `bool`
2. `string`

## FafOnline_SetFoe

```lua
bool, string FafOnline_SetFoe( id, on )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Adds that FAF player to the foes, or removes them.

**Arguments**

1. **id**
2. **on**

**Returns**

1. `bool`
2. `string`

## FafOnline_SetFriend

```lua
bool, string FafOnline_SetFriend( id, on )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Adds that FAF player to the friends, or removes them.

**Arguments**

1. **id**
2. **on**

**Returns**

1. `bool`
2. `string`

## FafOnline_SetServer

```lua
bool, string FafOnline_SetServer( name )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Plays on FAF's main or test server from now on.

**Arguments**

1. **name**

**Returns**

1. `bool`
2. `string`

## FafOnline_SignIn

```lua
FafOnline_SignIn()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Starts FAF's sign-in by device code.

## FafOnline_SignOut

```lua
FafOnline_SignOut( [forgetBrowser] )
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Forgets the kept sign-in and leaves FAF's lobby; with forgetBrowser also opens FAF's sign-out page in the browser. Returns ok, why.

**Arguments**

1. **forgetBrowser** (optional)

## FafOnline_Social

```lua
table FafOnline_Social()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

The player's FAF friends and foes: {friends = {[id] = true}, foes = {...}}.

**Returns**

1. `table`

## FafOnline_Status

```lua
table FafOnline_Status()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

The in-game launcher's FAF sign-in, lobby and match state. Absent on the original executable.

**Returns**

1. `table`

## FafOnline_StopHostedGame

```lua
FafOnline_StopHostedGame()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

Takes the hosted game off the list and ends its server.

## FafOnline_TakeDiscordJoin

```lua
string|nil FafOnline_TakeDiscordJoin()
```

*Interface · since 2026.12.004 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

The FAF game (uid) a friend's Join click in Discord asked for, once.

**Returns**

1. `string|nil`

## FafOnline_TakeResume

```lua
table FafOnline_TakeResume()
```

*Interface · since 2026.11.016 · [source](../../../src/moho/app/OnlineLauncher.cpp)*

What to do after a restart on another featured mod (once), or nil.

**Returns**

1. `table`
