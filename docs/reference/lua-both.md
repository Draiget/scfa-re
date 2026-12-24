<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua functions: both

Both: available in the simulation and in the interface. 70 functions, 0 of them added by this engine ([only those](lua-added.md)). The text beside each is the engine's own help line, as the console command `LUADOC` prints it.

## Global functions

| Function | Help | Added |
|---|---|---|
| `AITarget` | Create a target object |  |
| `Basename` | base = Basename(fullPath,stripExtension?) -- return the last component of a path |  |
| `BeginLoggingStats` | Begin logging stats |  |
| `BlueprintLoaderUpdateProgress` |  |  |
| `CreatePrefetchSet` | create an empty prefetch set |  |
| `CurrentThread` | thread=CurrentThread() -- get a handle to the running thread for later use with ResumeThread() or KillThread() |  |
| `Dirname` | base = Dirname(fullPath) -- return a path with trailing filename removed |  |
| `DiskFindFiles` | files = DiskFindFiles(directory, pattern) returns a list of files in a directory |  |
| `DiskGetFileInfo` | info = DiskGetFileInfo(filename) returns a table describing the given file, or false if the file doesn't exist. info.IsFolder -- true if the filename refers to a folder info.IsReadOnly -- true if file is read-only info.SizeBytes -- size of file in bytes info.LastWriteTime -- timestamp of last write to file |  |
| `DiskToLocal` | localPath = DiskToLocal(SysOrLocalPath) Converts a system path to a local path. Leaves path alone if already local. |  |
| `doscript` | doscript(script, [env]) -- run another script. The environment table, if given, will be used for the script's global variables. |  |
| `EndLoggingStats` | EndLoggingStats(bool exit) - End logging stats and optionally exit app |  |
| `EntityCategoryEmpty` | Test for an empty category |  |
| `EntityCategoryGetUnitList` | Get a list of units blueprint names from a category |  |
| `EnumColorNames` | table EnumColorNames() - returns a table containing strings of all the color names |  |
| `EulerToQuaternion` | quaternion EulerToQuaternion(float roll, float pitch, float yaw) - converts euler angles to a quaternion |  |
| `exists` | exists(name) -&gt; bool -- returns true if the given resource file exists |  |
| `FileCollapsePath` | path = FileCollapsePath(fullPath) -- collapse out any intermediate /./ or /../ directory names from a path |  |
| `ForkThread` | thread = ForkThread(function, ...) Spawns a new thread running the given function with the given args. |  |
| `GetCueBank` | cue,bank = GetCueBank(params) |  |
| `GetMovieDuration` | GetMovieDuration(localFileName) |  |
| `GetVersion` | GetVersion() -&gt; string |  |
| `IsDestroyed` | Has the c++ object been destroyed? |  |
| `KillThread` | KillThread(thread) -- destroy a thread started with ForkThread() |  |
| `LOG` | Print a log message |  |
| `MinLerp` | quaternion MinLerp(float alpha, quaternion L, quaternion R) - returns minimal lerp between L and R |  |
| `MinSlerp` | quaternion MinSlerp(float alpha, quaternion L, quaternion R) - returns minimal slerp between L and R |  |
| `OrientFromDir` | quaternion OrientFromDir(vector) |  |
| `PointVector` | Create a point vector(px,py,pz, vx,vy,vz) |  |
| `Rect` | Create a 2d Rectangle (x0,y0,x1,y1) |  |
| `RegisterBeamBlueprint` | BeamBlueprint { spec } - define a beam effect |  |
| `RegisterEmitterBlueprint` | EmitterBlueprint { spec } - define a particle emitter |  |
| `RegisterMeshBlueprint` | MeshBlueprint { spec } - define mesh properties |  |
| `RegisterProjectileBlueprint` | ProjectileBlueprint { spec } - define a type of projectile |  |
| `RegisterPropBlueprint` | PropBlueprint { spec } - define a type of prop |  |
| `RegisterTrailEmitterBlueprint` | TrailEmitterBlueprint { spec } - define a polytrail emitter |  |
| `RegisterUnitBlueprint` | UnitBlueprint { spec } - define a type of unit |  |
| `ResumeThread` | ResumeThread(thread) -- resume a thread that had been suspended with SuspendCurrentThread(). Does nothing if the thread was never paused. |  |
| `RPCSound` | RPCSound( {cue,bank,cutoff} ) - Make a sound parameters object |  |
| `SecondsPerTick` | SecondsPerTick() - Return how many seconds in a tick |  |
| `Sound` | Sound( {cue,bank,cutoff} ) - Make a sound parameters object |  |
| `SpecFootprints` | SpecFootprints { spec } -- define the footprint types for pathfinding |  |
| `SPEW` | Spew to log |  |
| `SuspendCurrentThread` | SuspendCurrentThread() -- suspend this thread indefinitely. Some external event must eventually call ResumeThread() to resume it. |  |
| `Trace` | Trace(true) -- turns on debug tracing Trace(false) -- turns it off again |  |
| `VAdd` | Addition of two vectors |  |
| `VDiff` | Difference of two vectors |  |
| `VDist2` | Distance between two 2d points (x1,y1,x2,y2) |  |
| `VDist2Sq` | Square of Distance between two 2d points (x1,y1,x2,y2) |  |
| `VDist3` | Distance between two 3d points (v1,v2) |  |
| `VDist3Sq` | Square of Distance between two 3d points (v1,v2) |  |
| `VDot` | Dot product of two vectors |  |
| `Vector` | Create a vector (x,y,z) |  |
| `Vector2` | Create a vector (x,y) |  |
| `VMult` | Multiplication of vector with scalar |  |
| `VPerpDot` | Perp dot product of two vectors |  |
| `WaitFor` | WaitFor(event) -- suspend this thread until the event is set |  |
| `WARN` | Pop up a warning dialog |  |

## CPrefetchSet

| Function | Help | Added |
|---|---|---|
| `CPrefetchSet:Reset` | CPrefetchSet:Reset() |  |
| `CPrefetchSet:Update` | CPrefetchSet:Update({d3d_textures=..., batch_textures=..., models=..., anims=...}) |  |

## EntityCategory

| Function | Help | Added |
|---|---|---|
| `EntityCategory:__add` | Generate a category list that is the sum of both categories |  |
| `EntityCategory:__mul` | Generate a category list that is an intersection of cat1 and cat2 |  |
| `EntityCategory:__sub` | Generate a category list of units that is of cat1 but not of cat2 |  |

## `MATH_` functions

| Function | Help | Added |
|---|---|---|
| `MATH_IRound` | Round a number to the nearest integer |  |
| `MATH_Lerp` | MATH_Lerp(s, a, b) or MATH_Lerp(s, sMin, sMax, a, b) -&gt; number -- linear interpolation from a (at s=0 or s=sMin) to b (at s=1 or s=sMax) |  |

## `STR_` functions

| Function | Help | Added |
|---|---|---|
| `STR_GetTokens` | table STR_GetTokens(string,delimiter) |  |
| `STR_itox` | string STR_itox(int) - converts an integer into a hexidecimal string |  |
| `STR_Utf8Len` | int STR_Utf8Len(string) - return the number of characters in a UTF-8 string |  |
| `STR_Utf8SubString` | string STR_Utf8SubString(string, start, count) - return a substring from start to count |  |
| `STR_xtoi` | int STR_xtoi(string) - converts a hexidecimal string to an integer |  |
