<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->

# Lua functions: simulation

Simulation: the game's rules: units, armies, AI. Mods that change gameplay call these. 707 functions, 9 of them added by this engine ([only those](lua-added.md)). The text beside each is the engine's own help line, as the console command `LUADOC` prints it.

## Global functions

| Function | Help | Added |
|---|---|---|
| `AddBuildRestriction` | AddBuildRestriction(army,category) - Add a category to the restricted list |  |
| `ArmyGetHandicap` | army |  |
| `ArmyInitializePrebuiltUnits` | army |  |
| `ArmyIsCivilian` | ArmyIsCivilian(army) |  |
| `ArmyIsOutOfGame` | ArmyIsOutOfGame(army) -- return true iff the indicated army has been defeated. |  |
| `AttachBeamEntityToEntity` | AttachBeamEntityToEntity(self, bone, other, bone, army, blueprint) |  |
| `AttachBeamToEntity` | AttachBeamToEntity(emitter, entity, tobone, army ) |  |
| `AudioSetLanguage` | AudioSetLanguage(name) |  |
| `ChangeUnitArmy` | ChangeUnitArmy(unit,armyIndex) Change a unit's army |  |
| `CheatsEnabled` | Return true iff cheats are enabled. Logs the cheat attempt no matter what. |  |
| `CoordinateAttacks` | CoordinateAttacks |  |
| `CreateAimController` | CreateAimController(weapon, label, turretBone, [barrelBone], [muzzleBone]) |  |
| `CreateAnimator` | CreateAnimator(unit) -- create a manipulator for playing animations |  |
| `CreateAttachedBeam` | CreateAttachedBeam(entity, bone, army, length, thickness, texture_filename) |  |
| `CreateAttachedEmitter` | CreateAttachedEmitter(entity, bone, army, emitter_blueprint) |  |
| `CreateBeamEmitter` | emitter = CreateBeamEmitter(blueprint,army) |  |
| `CreateBeamEmitterOnEntity` | emitter = CreateBeamEmitterOnEntity(entity, tobone, army, blueprint ) |  |
| `CreateBeamEntityToEntity` | CreateBeamEntityToEntity(entity, bone, other, bone, army, blueprint) |  |
| `CreateBeamToEntityBone` | CreateBeamToEntityBone(entity, bone, other, bone, army, thickness, texture_filename) |  |
| `CreateBuilderArmController` | CreateBuilderArmController(unit,turretBone, [barrelBone], [aimBone]) |  |
| `CreateCollisionDetector` | CreateCollisionDetector(unit) -- create a collision detection manipulator |  |
| `CreateDecal` | handle = CreateDecal(position, heading, textureName1, textureName2, type, sizeX, sizeZ, lodParam, duration, army, fidelity) |  |
| `CreateEconomyEvent` | event = CreateEconomyEvent(unit, energy, mass, timeInSeconds) |  |
| `CreateEmitterAtBone` | CreateEmitterAtBone(entity, bone, army, emitter_blueprint) |  |
| `CreateEmitterAtEntity` | CreateEmitterAtEntity(entity,army,emitter_bp_name) |  |
| `CreateEmitterOnEntity` | CreateEmitterOnEntity(entity,army,emitter_bp_name) |  |
| `CreateFootPlantController` | CreateFootPlantController(unit, footBone, kneeBone, hipBone, [straightLegs], [maxFootFall]) |  |
| `CreateInitialArmyUnit` | CreateInitialArmyUnit(armyName, initialUnitName |  |
| `CreateLight` | id = CreateLight(entity\|nil, bone\|nil, r, g, b, radius, intensity) | 2026.12.001 |
| `CreateLightParticle` | CreateLightParticle(entity, bone, army, size, lifetime, textureName, rampName) |  |
| `CreateLightParticleIntel` | CreateLightParticle(entity, bone, army, size, lifetime, textureName, rampName) |  |
| `CreateProp` | CreateProp(location,prop_blueprint_id) |  |
| `CreatePropHPR` | CreatePropHPR(blueprint, x, y, z, heading, pitch, roll) |  |
| `CreateResourceDeposit` | type, x, y, z, size |  |
| `CreateRotator` | manip = CreateRotator(unit, bone, axis, [goal], [speed], [accel], [goalspeed]) |  |
| `CreateSlaver` | manip = CreateSlaver(unit, dest_bone, src_bone) Create a manipulator which copies the motion of src_bone onto dst_bone. Priority matters! Only manipulators which come before the slave manipulator will be copied. |  |
| `CreateSlider` | CreateSlider(unit, bone, [goal_x, goal_y, goal_z, [speed, [world_space]]]) |  |
| `CreateSplat` | CreateSplat(position, heading, textureName, sizeX, sizeZ, lodParam, duration, army, fidelity) |  |
| `CreateSplatOnBone` | CreateSplatOnBone(boneName, offset, textureName, sizeX, sizeZ, lodParam, duration, army) Add a splat to the game at an entity bone position and heading. |  |
| `CreateStorageManip` | CreateStorageManip(unit, bone, resouceName, minX, minY, minZ, maxX, maxY, maxZ) |  |
| `CreateThrustController` | CreateThrustController(unit, label, thrustBone) |  |
| `CreateTrail` | CreateTrail(entity, bone, army, trail_blueprint) |  |
| `CreateUnit` | blueprint, army, tx, ty, tz, qx, qy, qz, qw, [layer] |  |
| `CreateUnit2` | blueprint, army, layer, x, z, heading |  |
| `CreateUnitHPR` | blueprint, army, x, y, z, pitch, yaw, roll |  |
| `Damage` | Damage(instigator, target, amount, damageType) |  |
| `DamageArea` | DamageArea(instigator,location,radius,amount,damageType,damageFriendly,[damageSelf]) |  |
| `DamageRing` | DamageRing(instigator,location,minRadius,maxRadius,amount,damageType,damageFriendly,[damageSelf]) |  |
| `DebugGetSelection` | Get DEBUG info for UI selection |  |
| `DestroyLight` | ok = DestroyLight(id) | 2026.12.001 |
| `DrawCircle` | Draw a 3d circle at a with size s and color c |  |
| `DrawLine` | Draw a 3d line from a to b with color c |  |
| `DrawLinePop` | Draw a 3d line from a to b with color c with a circle at the end of the target line |  |
| `DrawScreenTable` | DrawScreenTable(x, y, rows, [color], [size]) - debug lines pinned at screen pixels x, y, drawn this tick; each row a string or { label, value } | next release |
| `DrawWorldText` | DrawWorldText(position, text, color, [size]) - a debug label at a point on the map, drawn this tick | next release |
| `EconomyEventIsDone` | bool = EconomyEventIsDone(event) |  |
| `EndGame` | Signal the end of the game. Acts like a permanent pause. |  |
| `EntityCategoryContains` | See if a unit category contains this unit |  |
| `EntityCategoryCount` | Count how many units fit the specified category |  |
| `EntityCategoryCountAroundPosition` | Count how many units fit the specified category around a position |  |
| `EntityCategoryFilterDown` | Filter a list of units to only those found in the category |  |
| `FlattenMapRect` | FlattenRect(x, z, sizex, sizez, elevation) |  |
| `FlushIntelInRect` | FlushIntelInRect( minX, minZ, maxX, maxZ ) |  |
| `GenerateArmyStart` | army |  |
| `GenerateRandomOrientation` | rotation = GenerateRandomOrientation() |  |
| `GetArmyBrain` | army |  |
| `GetArmyUnitCap` | army |  |
| `GetArmyUnitCostTotal` | army |  |
| `GetBlueprint` | blueprint = GetBlueprint(entity) |  |
| `GetCurrentCommandSource` | Return the (1 based) index of the current command source. |  |
| `GetDepositsAroundPoint` | (X, Z, Radius, Type) |  |
| `GetEntitiesInRect` | Return the enitities inside the given rectangle |  |
| `GetEntityById` | Get entity by entity id |  |
| `GetFocusArmy` | GetFocusArmy() |  |
| `GetGameTick` | Get the current game time in ticks. The game time is the simulation time, that stops when the game is paused. |  |
| `GetGameTimeSeconds` | Get the current game time in seconds. The game time is the simulation time, that stops when the game is paused. |  |
| `GetMapSize` | sizeX, sizeZ = GetMapSize() |  |
| `GetMouseWorldPos` | vector GetMouseWorldPos() |  |
| `GetReclaimablesInRect` | Return the reclamable things inside the given rectangle |  |
| `GetSurfaceHeight` | type = GetSurfaceHeight(x,z) |  |
| `GetSystemTimeSecondsOnlyForProfileUse` | float GetSystemTimeSecondsOnlyForProfileUse() - returns System time in seconds |  |
| `GetTerrainHeight` | type = GetTerrainHeight(x,z) |  |
| `GetTerrainType` | type = GetTerrainType(x,z) |  |
| `GetTerrainTypeOffset` | type = GetTerrainTypeOffset(x,z) |  |
| `GetTimeForProfile` | (OriginTime) |  |
| `GetUnitBlueprintByName` | blueprint = GetUnitBlueprintByName(bpName) |  |
| `GetUnitById` | Get entity by entity id |  |
| `GetUnitsInRect` | Return the units inside the given rectangle |  |
| `HasLocalizedVO` | HasLocalizedVO(language) |  |
| `InitializeArmyAI` | army |  |
| `IsAlly` | IsAlly(army1,army2) |  |
| `IsBlip` | Blip = IsBlip(entity) |  |
| `IsCollisionBeam` | CollisionBeam = IsCollisionBeam(entity) |  |
| `IsCommandDone` | IsCommandDone |  |
| `IsEnemy` | IsEnemy(army1,army2) |  |
| `IsEntity` | bool = IsEntity(object) |  |
| `IsGameOver` | Return true if the game is over (i.e. EndGame() has been called). |  |
| `IsNeutral` | IsNeutral(army1,army2) |  |
| `IsProjectile` | Projectile = IsProjectile(entity) |  |
| `IsProp` | Prop = IsProp(entity) |  |
| `IssueAggressiveMove` | IssueAggressiveMove |  |
| `IssueAttack` | IssueAttack |  |
| `IssueBuildFactory` | IssueBuildFactory |  |
| `IssueBuildMobile` | IssueBuildMobile |  |
| `IssueCapture` | IssueCapture |  |
| `IssueClearCommands` | IssueClearCommands |  |
| `IssueClearFactoryCommands` | IssueClearFactoryCommands |  |
| `IssueDestroySelf` | IssueDestroySelf |  |
| `IssueDive` | IssueDive |  |
| `IssueFactoryAssist` | IssueFactoryAssist |  |
| `IssueFactoryRallyPoint` | IssueFactoryRallyPoint |  |
| `IssueFerry` | IssueFerry |  |
| `IssueFormAggressiveMove` | IssueFormAggressiveMove |  |
| `IssueFormAttack` | IssueFormAttack |  |
| `IssueFormMove` | IssueFormMove |  |
| `IssueFormPatrol` | IssueFormPatrol |  |
| `IssueGuard` | IssueGuard |  |
| `IssueKillSelf` | IssueKillSelf |  |
| `IssueMove` | IssueMove |  |
| `IssueMoveOffFactory` | IssueMoveOffFactory |  |
| `IssueNuke` | IssueNuke |  |
| `IssueOverCharge` | IssueOverCharge |  |
| `IssuePatrol` | IssuePatrol |  |
| `IssuePause` | IssuePause |  |
| `IssueReclaim` | IssueReclaim |  |
| `IssueRepair` | IssueRepair |  |
| `IssueSacrifice` | IssueSacrifice |  |
| `IssueScript` | IssueScript |  |
| `IssueSiloBuildNuke` | IssueSiloBuildNuke |  |
| `IssueSiloBuildTactical` | IssueSiloBuildTactical |  |
| `IssueStop` | IssueStop |  |
| `IssueTactical` | IssueTactical |  |
| `IssueTeleport` | IssueTeleport |  |
| `IssueTeleportToBeacon` | IssueTeleportToBeacon |  |
| `IssueTransportLoad` | IssueTransportLoad |  |
| `IssueTransportUnload` | IssueTransportUnload |  |
| `IssueTransportUnloadSpecific` | IssueTransportUnloadSpecific |  |
| `IssueUpgrade` | IssueUpgrade |  |
| `IsUnit` | Unit = IsUnit(entity) |  |
| `ListArmies` |  |  |
| `LUnitMove` | ScriptTask.LUnitMove(self,target) |  |
| `LUnitMoveNear` | ScriptTask.LUnitMoveNear(self,target,range) |  |
| `MetaImpact` | MetaImpact(instigator,location,fMaxRadius,iAmount,affectsCategory,[damageFriendly]) |  |
| `NotifyUpgrade` | NotifyUpgrade(from,to) |  |
| `OkayToMessWithArmy` | Return true if the current command source is authorized to mess with the given army. Or if cheats are enabled. |  |
| `ParseEntityCategory` | parse a string to generate a new entity category |  |
| `PlayLoop` | handle = PlayLoop(self,sndParams) |  |
| `print` | Print a log message |  |
| `Random` | Random([[min,] max]) |  |
| `RemoveBuildRestriction` | RemoveBuildRestriction(army,category) - Remove a category from the restricted list |  |
| `RemoveEconomyEvent` | RemoveEconomyEvent(unit, event) |  |
| `SelectedUnit` | unit = SelectedUnit() -- Returns the currently selected unit. For use at the lua console, so you can call Lua methods on a unit. |  |
| `SessionIsReplay` | Return true iff the active session is a replay session. |  |
| `SetAlliance` | SetAlliance(army1,army2,&lt;Neutral\|Enemy\|Ally&gt; |  |
| `SetAllianceOneWay` | SetAllianceOneWay(army1,army2,&lt;Neutral\|Enemy\|Ally&gt; |  |
| `SetAlliedVictory` | SetAlliedVictory(army,bool) |  |
| `SetArmyAIPersonality` | SetArmyAIPersonality(army,personality) |  |
| `SetArmyColor` | SetArmyColor(army,r,g,b) |  |
| `SetArmyColorIndex` | SetArmyColorIndex(army,index) |  |
| `SetArmyEconomy` | army, mass, energy |  |
| `SetArmyFactionIndex` | SetArmyFactionIndex(army,index) |  |
| `SetArmyOutOfGame` | SetArmyOutOfGame(army) -- indicate that the supplied army has been defeated. |  |
| `SetArmyPlans` | army, plans |  |
| `SetArmyShowScore` | SetArmyColor(army, bool) - determines if the user should be able to see the army score |  |
| `SetArmyStart` | army, x, z |  |
| `SetArmyStatsSyncArmy` | Set the army index for which to sync army stats (-1 for none) |  |
| `SetArmyUnitCap` | army, unitCap |  |
| `SetCommandSource` | (targetArmyIndex, sourceHumanIndex, Set or Unset) |  |
| `SetFocusArmy` | SetFocusArmy(armyIndex or -1) |  |
| `SetIgnoreArmyUnitCap` | army, flag |  |
| `SetIgnorePlayableRect` | army, flag |  |
| `SetLight` | ok = SetLight(id, r, g, b, radius, intensity) | 2026.12.001 |
| `SetLightOffset` | ok = SetLightOffset(id, x, y, z) | 2026.12.001 |
| `SetLightPosition` | ok = SetLightPosition(id, x, y, z) | 2026.12.001 |
| `SetLightSpot` | ok = SetLightSpot(id, dx, dy, dz, coneDegrees) | 2026.12.001 |
| `SetNavigatorPersonalPosMaxDistance` |  |  |
| `SetPlayableRect` | SetPlayableRect( minX, minZ, maxX, maxZ ) |  |
| `SetTerrainType` | SetTerrainType(x,z,type) |  |
| `SetTerrainTypeRect` | SetTerrainType(rect,type) |  |
| `ShouldCreateInitialArmyUnits` |  |  |
| `SimConExecute` | SimConExecute('command string') -- Perform a console command |  |
| `SplitProp` | SplitProp(original, blueprint_name) -- split a prop into multiple child props, one per bone; returns all the created props |  |
| `StopLoop` | StopLoop(self,handle) |  |
| `SubmitXMLArmyStats` | Request that we submit xml army stats to gpg.net. |  |
| `TryCopyPose` | TryCopyPose(unitFrom,entityTo,bCopyWorldTransform) |  |
| `Warp` | Warp( unit, location, [orientation] ) |  |

## `_` functions

| Function | Help | Added |
|---|---|---|
| `_c_CreateEntity` | _c_CreateEntity(spec) |  |
| `_c_CreateShield` | _c_CreateShield(spec) |  |

## CAiAttackerImpl

| Function | Help | Added |
|---|---|---|
| `CAiAttackerImpl:AttackerWeaponsBusy` | Returns if the attacker has any weapon that is currently attacking any enemies |  |
| `CAiAttackerImpl:CanAttackTarget` | Loop through the weapons to see if the target can be attacked |  |
| `CAiAttackerImpl:FindBestEnemy` | Find the best enemy target for a weapon |  |
| `CAiAttackerImpl:ForceEngage` | Force to engage enemy target |  |
| `CAiAttackerImpl:GetDesiredTarget` | Get the desired target |  |
| `CAiAttackerImpl:GetMaxWeaponRange` | Loop through the weapons to find the weapon with the longest range that is not manual fire |  |
| `CAiAttackerImpl:GetPrimaryWeapon` | Loop through the weapons to find our primary weapon |  |
| `CAiAttackerImpl:GetTargetWeapon` | Loop through the weapons to find one that we can use to attack target |  |
| `CAiAttackerImpl:GetUnit` | Returns the unit this attacker is bound to. |  |
| `CAiAttackerImpl:GetWeaponCount` | Return the count of weapons |  |
| `CAiAttackerImpl:HasSlavedTarget` | Check if the attack has a slaved weapon that currently has a target |  |
| `CAiAttackerImpl:IsTargetExempt` | Check if the target is exempt from being attacked |  |
| `CAiAttackerImpl:IsTooClose` | Check if the target is too close to our weapons |  |
| `CAiAttackerImpl:IsWithinAttackRange` | Check if the target is within any weapon range |  |
| `CAiAttackerImpl:ResetReportingState` | Reset reporting state |  |
| `CAiAttackerImpl:SetDesiredTarget` | Set the desired target |  |
| `CAiAttackerImpl:Stop` | Stop the attacker |  |

## CAiBrain

| Function | Help | Added |
|---|---|---|
| `CAiBrain:AddArmyStat` | AddArmyStat(statname,val) |  |
| `CAiBrain:AssignThreatAtPosition` | CAiBrain:AssignThreatAtPosition(position, threatValue[, decayRate[, threatTypeName]]) - adds `threatValue` to the influence cell containing `position`, then re-derives the matching decay lane. `decayRate` is clamped to `[0, 1]` and defaults to `-1` (binary substitutes 0.01) |  |
| `CAiBrain:AssignUnitsToPlatoon` | CAiBrain:AssignUnitsToPlatoon(platoonOrName, unitTable, squadClass, squadName) - moves every unit from `unitTable` into the named platoon's `squadClass` squad (creating the squad if it doesn't exist), removing them from any other platoon they currently belong to |  |
| `CAiBrain:BuildPlatoon` | CAiBrain:BuildPlatoon(buildPlanTable, builderTable, countMultiplier) - issues build commands for each `(blueprintId, ?, baseCount)` row, multiplied by `countMultiplier`, rotating across `builderTable` builders |  |
| `CAiBrain:BuildStructure` | brain:BuildStructure(builder, structureName, locationInfo) |  |
| `CAiBrain:BuildUnit` | brain:BuildUnit() |  |
| `CAiBrain:CanBuildPlatoon` | CAiBrain:CanBuildPlatoon(platoonTemplate, suggestedFactories?) - returns either nil (cannot build) or a table of concrete factory units that can collectively build every row of the template; optionally restricted to `suggestedFactories` |  |
| `CAiBrain:CanBuildStructureAt` | brain:CanBuildStructureAt(blueprint, location) |  |
| `CAiBrain:CheckBlockingTerrain` | CAiBrain:CheckBlockingTerrain( startPos, endPos, arcType ) |  |
| `CAiBrain:CreateResourceBuildingNearest` | brain:CreateResourceBuildingNearest(structureName, posX, posY) |  |
| `CAiBrain:CreateUnitNearSpot` | brain:CreateUnitNearSpot(unitName, posX, posY) |  |
| `CAiBrain:DecideWhatToBuild` | brain:DecideWhatToBuild(builder, type, buildingTypes) |  |
| `CAiBrain:DisbandPlatoon` | CAiBrain:DisbandPlatoon() |  |
| `CAiBrain:DisbandPlatoonUniquelyNamed` | CAiBrain:DisbandPlatoonUniquelyNamed() |  |
| `CAiBrain:FindClosestArmyWithBase` | CAiBrain:FindClosestArmyWithBase(allianceState) - returns the brain of the closest army (filtered by alliance with this brain) that owns at least one structure, or nil |  |
| `CAiBrain:FindPlaceToBuild` | brain:FindPlaceToBuild(type, structureName, buildingTypes, relative, builder, optIgnoreAlliance, optOverridePosX, optOverridePosZ, optIgnoreThreatOver) |  |
| `CAiBrain:FindUnit` | brain:FindUnit(unitCategory, needToBeIdle) -- Return an unit that matches the unit name (can specify idle or not) |  |
| `CAiBrain:FindUnitToUpgrade` | brain:FindUnitToUpgrade(upgradeList) -- Return a unit and it's upgrade blueprint |  |
| `CAiBrain:FindUpgradeBP` | brain:FindUpgradeBP(unitName, upgradeList) -- Return an upgrade blueprint for the unit passed in |  |
| `CAiBrain:GetArmyIndex` | Returns the ArmyIndex of the army represented by this brain |  |
| `CAiBrain:GetArmyStartPos` | brain:GetArmyStartPos() |  |
| `CAiBrain:GetArmyStat` | brain:GetArmyStat(StatName,defaultValue) |  |
| `CAiBrain:GetAttackVectors` | CAiBrain:GetAttackVectors() |  |
| `CAiBrain:GetAvailableFactories` | CAiBrain:GetAvailableFactories([referencePosition[, maxDistance]]) - returns a Lua table of live non-busy factory units owned by this brain, optionally filtered by XZ distance to a reference world position |  |
| `CAiBrain:GetBlueprintStat` | Return a blueprint stat filtered by category |  |
| `CAiBrain:GetCurrentEnemy` | Return this brain's current enemy |  |
| `CAiBrain:GetCurrentUnits` | Return how many units of the given categories exist |  |
| `CAiBrain:GetEconomyIncome` | CAiBrain:GetEconomyIncome() |  |
| `CAiBrain:GetEconomyRequested` | CAiBrain:GetEconomyRequested() |  |
| `CAiBrain:GetEconomyStored` | CAiBrain:GetEconomyStored() |  |
| `CAiBrain:GetEconomyStoredRatio` | brain:GetEconomyStoredRatio(resourceType) |  |
| `CAiBrain:GetEconomyTrend` | CAiBrain:GetEconomyTrend() |  |
| `CAiBrain:GetEconomyUsage` | CAiBrain:GetEconomyUsage() |  |
| `CAiBrain:GetFactionIndex` | Returns the faction of the army represented by this brain |  |
| `CAiBrain:GetHighestThreatPosition` | CAiBrain:GetHighestThreatPosition(radius, restrictToOnMap[, threatTypeName[, armyIndex]]) - returns `(position, threat)` for the cell with the highest threat across this brain's influence map. Ties are broken by closeness to the army start position |  |
| `CAiBrain:GetListOfUnits` | brain:GetListOfUnits(entityCategory, needToBeIdle, requireBuilt) |  |
| `CAiBrain:GetMapWaterRatio` | CAiBrain:GetMapWaterRatio() |  |
| `CAiBrain:GetNoRushTicks` | CAiBrain:GetNoRushTicks() |  |
| `CAiBrain:GetNumPlatoonsTemplateNamed` | GetNumPlatoonsTemplateNamed |  |
| `CAiBrain:GetNumPlatoonsWithAI` | GetNumPlatoonsWithAI |  |
| `CAiBrain:GetNumUnitsAroundPoint` | CAiBrain:GetNumUnitsAroundPoint() |  |
| `CAiBrain:GetPersonality` | Return the personality for this brain to use |  |
| `CAiBrain:GetPlatoonsList` | CAiBrain:GetPlatoonsList() |  |
| `CAiBrain:GetPlatoonUniquelyNamed` | CAiBrain:GetPlatoonUniquelyNamed() |  |
| `CAiBrain:GetThreatAtPosition` | CAiBrain:GetThreatAtPosition(position, ringRadius, restrictToOnMap[, threatTypeName[, armyIndex]]) - samples the army influence map around `position` (as cell coordinates) and returns the aggregate threat value for the given threat type, optionally filtered to one army |  |
| `CAiBrain:GetThreatBetweenPositions` | CAiBrain:GetThreatBetweenPositions(positionA, positionB, useRingMode, restrictToOnMap[, threatTypeName[, armyIndex]]) - samples threat along a grid-aligned path between two world positions and returns the aggregated value |  |
| `CAiBrain:GetThreatsAroundPosition` | CAiBrain:GetThreatsAroundPosition( position, ring, restriction, [threatType], [armyIndex] ) |  |
| `CAiBrain:GetUnitBlueprint` | blueprint = brain:GetUnitBlueprint(bpName) |  |
| `CAiBrain:GetUnitsAroundPoint` | CAiBrain:GetUnitsAroundPoint() |  |
| `CAiBrain:GiveResource` | GiveResource(type,amount) |  |
| `CAiBrain:GiveStorage` | GiveStorage(type,amount) |  |
| `CAiBrain:IsAnyEngineerBuilding` | brain:IsAnyEngineerBuilding(category) |  |
| `CAiBrain:IsOpponentAIRunning` | Returns true if opponent AI should be running |  |
| `CAiBrain:MakePlatoon` | CAiBrain:MakePlatoon(nameOrTable, plan?) - creates a platoon from a (name, plan) pair of strings, or builds a multi-squad platoon from a table of {platoonName, planName, [bp, ?, count, squadClass, squadName]...} entries |  |
| `CAiBrain:NumCurrentlyBuilding` | brain:NumCurrentlyBuilding( entityCategoryOfBuildee, entityCategoryOfBuilder ) |  |
| `CAiBrain:PickBestAttackVector` | CAiBrain:PickBestAttackVector() |  |
| `CAiBrain:PlatoonExists` | CAiBrain:PlatoonExists() |  |
| `CAiBrain:RemoveArmyStatsTrigger` | Remove an army stats trigger |  |
| `CAiBrain:SetArmyStat` | SetArmyStat(statname,val) |  |
| `CAiBrain:SetArmyStatsTrigger` | Sets an army stat trigger |  |
| `CAiBrain:SetCurrentEnemy` | Set the current enemy for this brain to attack |  |
| `CAiBrain:SetCurrentPlan` | Set the current plan for this brain to run |  |
| `CAiBrain:SetGreaterOf` | SetGreaterOf(statname,val) |  |
| `CAiBrain:SetResourceSharing` | SetResourceSharing(bool) |  |
| `CAiBrain:SetUpAttackVectorsToArmy` | CAiBrain:SetUpAttackVectorsToArmy() |  |
| `CAiBrain:TakeResource` | taken = TakeResource(type,amount) |  |

## CAimManipulator

| Function | Help | Added |
|---|---|---|
| `CAimManipulator:GetHeadingPitch` | AimManipulator:GetHeadingPitch() |  |
| `CAimManipulator:OnTarget` | AimManipulator:OnTarget() |  |
| `CAimManipulator:SetAimHeadingOffset` | AimManipulator:SetAimHeadingOffset( offset ) |  |
| `CAimManipulator:SetEnabled` | AimManipulator:SetEnabled(flag) |  |
| `CAimManipulator:SetFiringArc` | AimManipulator:SetFiringArc(minHeading, maxHeading, headingMaxSlew, minPitch, maxPitch, pitchMaxSlew) |  |
| `CAimManipulator:SetHeadingPitch` | AimManipulator:SetHeadingPitch( heading, pitch ) |  |
| `CAimManipulator:SetResetPoseTime` | AimManipulator:SetResetPoseTime(resetTime) |  |

## CAiNavigatorImpl

| Function | Help | Added |
|---|---|---|
| `CAiNavigatorImpl:AbortMove` | Abort the current move and put the navigator back to an idle state |  |
| `CAiNavigatorImpl:AtGoal` |  |  |
| `CAiNavigatorImpl:BroadcastResumeTaskEvent` | Broadcast event to resume any listening task that is currently suspended |  |
| `CAiNavigatorImpl:CanPathToGoal` |  |  |
| `CAiNavigatorImpl:FollowingLeader` |  |  |
| `CAiNavigatorImpl:GetCurrentTargetPos` | This returns the current navigator target position for the unit |  |
| `CAiNavigatorImpl:GetGoalPos` | This returns the current goal position of our navigator |  |
| `CAiNavigatorImpl:GetStatus` |  |  |
| `CAiNavigatorImpl:HasGoodPath` |  |  |
| `CAiNavigatorImpl:IgnoreFormation` |  |  |
| `CAiNavigatorImpl:IsIgnorningFormation` |  |  |
| `CAiNavigatorImpl:SetDestUnit` | Set the navigator's destination as another unit (chase/follow) |  |
| `CAiNavigatorImpl:SetGoal` | Set the navigator's destination as a particular position |  |
| `CAiNavigatorImpl:SetSpeedThroughGoal` | Set flag in navigator so the unit will know whether to stop at final goal or speed through it. This would be set to True during a patrol or a series of waypoints in a complex path. |  |

## CAiPersonality

| Function | Help | Added |
|---|---|---|
| `CAiPersonality:AdjustDelay` | CAiPersonality:AdjustDelay() |  |
| `CAiPersonality:GetAirUnitsEmphasis` | CAiPersonality:GetAirUnitsEmphasis() |  |
| `CAiPersonality:GetArmySize` | CAiPersonality:GetArmySize() |  |
| `CAiPersonality:GetAttackFrequency` | CAiPersonality:GetAttackFrequency() |  |
| `CAiPersonality:GetBotUnitsEmphasis` | CAiPersonality:GetBotUnitsEmphasis() |  |
| `CAiPersonality:GetChatFrequency` | CAiPersonality:GetChatFrequency() |  |
| `CAiPersonality:GetChatPersonality` | CAiPersonality:GetChatPersonality() |  |
| `CAiPersonality:GetCoordinatedAttacks` | CAiPersonality:GetCoordinatedAttacks() |  |
| `CAiPersonality:GetCounterForces` | CAiPersonality:GetCounterForces() |  |
| `CAiPersonality:GetDefenseDriven` | CAiPersonality:GetDefenseDriven() |  |
| `CAiPersonality:GetDifficulty` | CAiPersonality:GetDifficulty() |  |
| `CAiPersonality:GetDirectDamageEmphasis` | CAiPersonality:GetDirectDamageEmphasis() |  |
| `CAiPersonality:GetEconomyDriven` | CAiPersonality:GetEconomyDriven() |  |
| `CAiPersonality:GetExpansionDriven` | CAiPersonality:GetExpansionDriven() |  |
| `CAiPersonality:GetFactoryTycoon` | CAiPersonality:GetFactoryTycoon() |  |
| `CAiPersonality:GetFavouriteStructures` | CAiPersonality:GetFavouriteStructures() |  |
| `CAiPersonality:GetFavouriteUnits` | CAiPersonality:GetFavouriteUnits() |  |
| `CAiPersonality:GetFormationUse` | CAiPersonality:GetFormationUse() |  |
| `CAiPersonality:GetInDirectDamageEmphasis` | CAiPersonality:GetInDirectDamageEmphasis() |  |
| `CAiPersonality:GetIntelBuildingTycoon` | CAiPersonality:GetIntelBuildingTycoon() |  |
| `CAiPersonality:GetIntelGathering` | CAiPersonality:GetIntelGathering() |  |
| `CAiPersonality:GetPersonalityName` | CAiPersonality:GetPersonalityName() |  |
| `CAiPersonality:GetPlatoonSize` | CAiPersonality:GetPlatoonSize() |  |
| `CAiPersonality:GetQuittingTendency` | CAiPersonality:GetQuittingTendency() |  |
| `CAiPersonality:GetRepeatAttackFrequency` | CAiPersonality:GetRepeatAttackFrequency() |  |
| `CAiPersonality:GetSeaUnitsEmphasis` | CAiPersonality:GetSeaUnitsEmphasis() |  |
| `CAiPersonality:GetSpecialtyForcesEmphasis` | CAiPersonality:GetSpecialtyForcesEmphasis() |  |
| `CAiPersonality:GetSuperWeaponTendency` | CAiPersonality:GetSuperWeaponTendency() |  |
| `CAiPersonality:GetSupportUnitsEmphasis` | CAiPersonality:GetSupportUnitsEmphasis() |  |
| `CAiPersonality:GetSurvivalEmphasis` | CAiPersonality:GetSurvivalEmphasis() |  |
| `CAiPersonality:GetTankUnitsEmphasis` | CAiPersonality:GetTankUnitsEmphasis() |  |
| `CAiPersonality:GetTargetSpread` | CAiPersonality:GetTargetSpread() |  |
| `CAiPersonality:GetTeamSupport` | CAiPersonality:GetTeamSupport() |  |
| `CAiPersonality:GetTechAdvancement` | CAiPersonality:GetTechAdvancement() |  |
| `CAiPersonality:GetUpgradesDriven` | CAiPersonality:GetUpgradesDriven() |  |

## CAnimationManipulator

| Function | Help | Added |
|---|---|---|
| `CAnimationManipulator:GetAnimationDuration` | duration = AnimationManipulator:GetAnimationDuration() |  |
| `CAnimationManipulator:GetAnimationFraction` | fraction = AnimationManipulator:GetAnimationFraction() |  |
| `CAnimationManipulator:GetAnimationTime` | time = AnimationManipulator:GetAnimationTime() |  |
| `CAnimationManipulator:GetRate` | rate = AnimationManipulator:GetRate() |  |
| `CAnimationManipulator:PlayAnim` | AnimManipulator:PlayAnim(entity, animName, looping=false) |  |
| `CAnimationManipulator:SetAnimationFraction` | AnimationManipulator:SetAnimationFraction(fraction) |  |
| `CAnimationManipulator:SetAnimationTime` | AnimationManipulator:SetAnimationTime(fraction) |  |
| `CAnimationManipulator:SetBoneEnabled` | AnimationManipulator:SetBoneEnabled(bone, value, include_decscendants=true) |  |
| `CAnimationManipulator:SetDirectionalAnim` | AnimationManipulator:SetDirectionalAnim(bool) |  |
| `CAnimationManipulator:SetDisableOnSignal` | AnimationManipulator:SetDisableOnSignal(bool) |  |
| `CAnimationManipulator:SetOverwriteMode` | AnimationManipulator:SetOverwriteMode(bool) |  |
| `CAnimationManipulator:SetRate` | AnimationManipulator:SetRate(rate) Set the relative rate at which this anim plays; 1.0 is normal speed. Rate can be negative to play backwards or 0 to pause. |  |

## CBoneEntityManipulator

| Function | Help | Added |
|---|---|---|
| `CBoneEntityManipulator:SetPivot` | manip:SetPivot(x,y,z) -- Set the pivot point of the attached bone |  |

## CBuilderArmManipulator

| Function | Help | Added |
|---|---|---|
| `CBuilderArmManipulator:GetHeadingPitch` | CBuilderArmManipulator:GetHeading() |  |
| `CBuilderArmManipulator:SetAimingArc` | BuilderArmManipulator:SetAimingArc(minHeading, maxHeading, headingMaxSlew, minPitch, maxPitch, pitchMaxSlew) |  |
| `CBuilderArmManipulator:SetHeadingPitch` | CBuilderArmManipulator:SetHeadingPitch( heading, pitch ) |  |

## CCollisionManipulator

| Function | Help | Added |
|---|---|---|
| `CCollisionManipulator:Disable` | Fixme: this should just use base manipulator enable/disable |  |
| `CCollisionManipulator:Enable` | Fixme: this should just use base manipulator enable/disable |  |
| `CCollisionManipulator:EnableTerrainCheck` | Make manipulator check for terrain height intersection |  |
| `CCollisionManipulator:WatchBone` | CollisionDetector:WatchBone(bone) -- add the given bone to those watched by this manipulator |  |

## CDamage

| Function | Help | Added |
|---|---|---|
| `CDamage:GetInstigator` | CDamage:GetInstigator() |  |
| `CDamage:GetTarget` | CDamage:GetTarget() |  |
| `CDamage:SetInstigator` | CDamage:SetInstigator() |  |
| `CDamage:SetTarget` | CDamage:SetTarget() |  |

## CDecalHandle

| Function | Help | Added |
|---|---|---|
| `CDecalHandle:Destroy` | DecalHandle:Destroy() |  |

## CollisionBeamEntity

| Function | Help | Added |
|---|---|---|
| `CollisionBeamEntity:__init` | beam = CreateCollisionBeam(spec) spec is a table with the following fields defined: spec.Weapon = &lt;weapon to attach to&gt; spec.OtherBone = &lt;bone of weapon's unit to attach to&gt; spec.CollisionCheckInterval = &lt;interval in ticks&gt; spec.BeamBone = &lt;which end of beam to attach&gt; |  |
| `CollisionBeamEntity:Disable` | CollisionBeamEntity:Disable() |  |
| `CollisionBeamEntity:Enable` | CollisionBeamEntity:Enable() |  |
| `CollisionBeamEntity:GetLauncher` | CollisionBeamEntity:GetLauncher() |  |
| `CollisionBeamEntity:IsEnabled` | bool = CollisionBeamEntity:IsEnabled() |  |
| `CollisionBeamEntity:SetBeamFx` | CollisionBeamEntity:SetBeamFx(beamEmitter, checkCollision) -- set an emitter to be controlled by this beam. Its length parameter will be set from the beam entity's collision distance. |  |

## CPlatoon

| Function | Help | Added |
|---|---|---|
| `CPlatoon:AggressiveMoveToLocation` | CPlatoon:AggressiveMoveToLocation() |  |
| `CPlatoon:AttackTarget` | CPlatoon:AttackTarget() |  |
| `CPlatoon:CalculatePlatoonThreat` | CPlatoon:CalculatePlatoonThreat() |  |
| `CPlatoon:CalculatePlatoonThreatAroundPosition` | CPlatoon:CalculatePlatoonThreatAroundPosition() |  |
| `CPlatoon:CanAttackTarget` | CPlatoon:CanAttackTarget() |  |
| `CPlatoon:CanConsiderFormingPlatoon` | CPlatoon:CanConsiderFormingPlatoon() |  |
| `CPlatoon:CanFormPlatoon` | CPlatoon:CanFormPlatoon() |  |
| `CPlatoon:Destroy` | CPlatoon:Destroy() |  |
| `CPlatoon:DisbandOnIdle` | CPlatoon:DisbandOnIdle() |  |
| `CPlatoon:FerryToLocation` | CPlatoon:FerryToLocation() |  |
| `CPlatoon:FindClosestUnit` | CPlatoon:FindClosestUnit() |  |
| `CPlatoon:FindClosestUnitToBase` | CPlatoon:FindClosestUnitToBase() |  |
| `CPlatoon:FindFurthestUnit` | CPlatoon:FindFurthestUnit() |  |
| `CPlatoon:FindHighestValueUnit` | CPlatoon:FindHighestValueUnit() |  |
| `CPlatoon:FindPrioritizedUnit` | CPlatoon:FindPrioritizedUnit() |  |
| `CPlatoon:FormPlatoon` | CPlatoon:FormPlatoon() |  |
| `CPlatoon:GetAIPlan` | CPlatoon:GetAIPlan() |  |
| `CPlatoon:GetBrain` | CPlatoon:GetBrain() |  |
| `CPlatoon:GetFactionIndex` | CPlatoon:GetFactionIndex() |  |
| `CPlatoon:GetFerryBeacons` | CPlatoon:GetFerryBeacons() |  |
| `CPlatoon:GetPersonality` | CPlatoon:GetPersonality() |  |
| `CPlatoon:GetPlatoonLifetimeStats` | CPlatoon:GetPlatoonLifetimeStats() |  |
| `CPlatoon:GetPlatoonPosition` | CPlatoon:GetPlatoonPosition() |  |
| `CPlatoon:GetPlatoonUniqueName` | CPlatoon:GetPlatoonUniqueName() |  |
| `CPlatoon:GetPlatoonUnits` | platoon:GetPlatoonUnits() |  |
| `CPlatoon:GetSquadPosition` | CPlatoon:GetSquadPosition() |  |
| `CPlatoon:GetSquadUnits` | CPlatoon:GetSquadUnits() |  |
| `CPlatoon:GuardTarget` | CPlatoon:GuardTarget() |  |
| `CPlatoon:IsAttacking` | CPlatoon:IsAttacking() |  |
| `CPlatoon:IsCommandsActive` | CPlatoon:IsCommandsActive() |  |
| `CPlatoon:IsFerrying` | CPlatoon:IsFerrying() |  |
| `CPlatoon:IsMoving` | CPlatoon:IsMoving() |  |
| `CPlatoon:IsOpponentAIRunning` | CPlatoon:IsOpponentAIRunning() |  |
| `CPlatoon:IsPatrolling` | CPlatoon:IsPatrolling() |  |
| `CPlatoon:LoadUnits` | CPlatoon:LoadUnits() |  |
| `CPlatoon:MoveToLocation` | CPlatoon:MoveToLocation() |  |
| `CPlatoon:MoveToTarget` | CPlatoon:MoveToTarget() |  |
| `CPlatoon:Patrol` | CPlatoon:Patrol() |  |
| `CPlatoon:PlatoonCategoryCount` | Count how many units fit the specified category |  |
| `CPlatoon:PlatoonCategoryCountAroundPosition` | Count how many units fit the specified category around a position |  |
| `CPlatoon:SetPlatoonFormationOverride` | CPlatoon:SetPlatoonFormationOverride() |  |
| `CPlatoon:SetPrioritizedTargetList` | CPlatoon:SetPrioritizedTargetList() |  |
| `CPlatoon:Stop` | CPlatoon:Stop() |  |
| `CPlatoon:SwitchAIPlan` | CPlatoon:SwitchAIPlan() |  |
| `CPlatoon:UniquelyNamePlatoon` | CPlatoon:UniquelyNamePlatoon() |  |
| `CPlatoon:UnloadAllAtLocation` | CPlatoon:UnloadAllAtLocation() |  |
| `CPlatoon:UnloadUnitsAtLocation` | CPlatoon:UnloadUnitsAtLocation() |  |
| `CPlatoon:UseFerryBeacon` | CPlatoon:UseFerryBeacon() |  |
| `CPlatoon:UseTeleporter` | CPlatoon:UseTeleporter() |  |

## CRotateManipulator

| Function | Help | Added |
|---|---|---|
| `CRotateManipulator:ClearFollowBone` | RotateManipulator:ClearFollowBone() |  |
| `CRotateManipulator:ClearGoal` | RotateManipulator:ClearGoal() |  |
| `CRotateManipulator:GetCurrentAngle` | RotateManipulator:GetCurrentAngle() |  |
| `CRotateManipulator:SetAccel` | RotateManipulator:SetAccel(degrees_per_second_squared) |  |
| `CRotateManipulator:SetCurrentAngle` | RotateManipulator:SetCurrentAngle(angle) |  |
| `CRotateManipulator:SetFollowBone` | RotateManipulator:SetFollowBone(bone) |  |
| `CRotateManipulator:SetGoal` | RotateManipulator:SetGoal(self, degrees) |  |
| `CRotateManipulator:SetSpeed` | RotateManipulator:SetSpeed(self, degrees_per_second) |  |
| `CRotateManipulator:SetSpinDown` | RotateManipulator:SetSpinDown(self, flag) |  |
| `CRotateManipulator:SetTargetSpeed` | RotateManipulator:SetTargetSpeed(degrees_per_second) |  |

## CSlaveManipulator

| Function | Help | Added |
|---|---|---|
| `CSlaveManipulator:SetMaxRate` | SlaveManipulator:SetMaxRate(self, degrees_per_second) |  |

## CSlideManipulator

| Function | Help | Added |
|---|---|---|
| `CSlideManipulator:BeenDestroyed` | CSlideManipulator:BeenDestroyed() |  |
| `CSlideManipulator:SetAcceleration` | CSlideManipulator:SetAcceleration(acc) |  |
| `CSlideManipulator:SetDeceleration` | CSlideManipulator:SetDeceleration(dec) |  |
| `CSlideManipulator:SetGoal` | RotateManipulator:SetGoal(self, degrees) |  |
| `CSlideManipulator:SetSpeed` | RotateManipulator:SetSpeed(self, degrees_per_second) |  |
| `CSlideManipulator:SetWorldUnits` | CSlideManipulator:SetWorldUnits(bool) |  |

## CThrustManipulator

| Function | Help | Added |
|---|---|---|
| `CThrustManipulator:SetThrustingParam` | ThrustManipulator:SetThrustingParam(xCapMin, xCapMax, yCapMin, yCapMax, zCapMin, zCapMax, turnForceMult, turnSpeed) |  |

## CUnitScriptTask

| Function | Help | Added |
|---|---|---|
| `CUnitScriptTask:GetUnit` | Get the unit performing the task |  |
| `CUnitScriptTask:SetAIResult` | Set the AI result, success or fail |  |

## Entity

| Function | Help | Added |
|---|---|---|
| `Entity:AddLocalImpulse` | AddLocalImpulse(self, Ix, Iy, Iz, Px, Py, Pz) |  |
| `Entity:AddManualScroller` | Entity:AddManualScroller(scrollSpeed1, scrollSpeed2) |  |
| `Entity:AddPingPongScroller` | Entity:AddPingPongScroller(ping1, pingSpeed1, pong1, pongSpeed1, ping2, pingSpeed2, pong2, pongSpeed2) |  |
| `Entity:AddShooter` | AddShooter(shooter) |  |
| `Entity:AddThreadScroller` | Entity:AddThreadScroller(sideDist, scrollMult) |  |
| `Entity:AddWorldImpulse` | AddWorldImpulse(self, Ix, Iy, Iz, Px, Py, Pz) |  |
| `Entity:AdjustHealth` | Entity:AdjustHealth(instigator, delta) |  |
| `Entity:AttachBoneTo` | Entity:AttachBoneTo(selfbone, entity, bone) |  |
| `Entity:AttachBoneToEntityBone` | Attach a unit bone position to an entity bone position |  |
| `Entity:AttachTo` | Entity:AttachTo(entity, bone) |  |
| `Entity:BeenDestroyed` | Entity:BeenDestroyed() |  |
| `Entity:CreateProjectile` | Entity:CreateProjectile(proj_bp, [ox, oy, oz], [dx, dy, dz] |  |
| `Entity:CreateProjectileAtBone` | Entity:CreateProjectileAtBone(projectile_blueprint, bone) |  |
| `Entity:CreatePropAtBone` | Entity:CreatePropAtBone(boneindex,prop_blueprint_id) |  |
| `Entity:Destroy` | Entity:Destroy() |  |
| `Entity:DetachAll` | Entity:DetachAll(bone,[skipBallistic]) |  |
| `Entity:DetachFrom` | Entity:DetachFrom([skipBallistic]) |  |
| `Entity:DisableIntel` | Intel:DisableIntel(type) |  |
| `Entity:EnableIntel` | EnableIntel(type) |  |
| `Entity:FallDown` | Entity:FallDown(dx,dy,dz,force) -- start falling down |  |
| `Entity:GetAIBrain` | GetAIBrain(self) |  |
| `Entity:GetArmy` | GetArmy(self) |  |
| `Entity:GetBlueprint` | blueprint = Entity:GetBlueprint() |  |
| `Entity:GetBoneCount` | Entity:GetBoneCount() -- returns number of bones in this entity's skeleton |  |
| `Entity:GetBoneDirection` | Entity:GetBoneDirection(bone_name) |  |
| `Entity:GetBoneName` | Entity:GetBoneName(i) -- return the name of the i'th bone of this entity (counting from 0) |  |
| `Entity:GetCollisionExtents` | Entity:GetCollisionExtents() |  |
| `Entity:GetEntityId` | Entity:GetEntityId() |  |
| `Entity:GetFractionComplete` | Entity:GetFractionComplete() |  |
| `Entity:GetHeading` | Entity:GetHeading() |  |
| `Entity:GetHealth` | Entity:GetHealth() |  |
| `Entity:GetIntelRadius` | GetIntelRadius(type) |  |
| `Entity:GetMaxHealth` | Entity:GetMaxHealth() |  |
| `Entity:GetOrientation` | Entity:GetOrientation() |  |
| `Entity:GetParent` | Entity:GetParent() |  |
| `Entity:GetPosition` | Entity:GetPosition([bone_name]) |  |
| `Entity:GetPositionXYZ` | Entity:GetPositionXYZ([bone_name]) |  |
| `Entity:GetScale` | Entity:GetScale() -&gt; sx,sy,sz -- return current draw scale of this entity |  |
| `Entity:InitIntel` | InitIntel(army,type,&lt;radius&gt;) |  |
| `Entity:IsIntelEnabled` | IsIntelEnabled(type) |  |
| `Entity:IsValidBone` | Entity:IsValidBone(nameOrIndex,allowNil=false) |  |
| `Entity:Kill` | Entity:Kill(instigator,type,excessDamageRatio) |  |
| `Entity:PlaySound` | Entity:PlaySound(params) |  |
| `Entity:PushOver` | Entity:PushOver(nx, ny, nz, depth) |  |
| `Entity:ReachedMaxShooters` | ReachedMaxShooters() |  |
| `Entity:RemoveScroller` | Entity:RemoveScroller() |  |
| `Entity:RemoveShooter` | RemoveShooter(shooter) |  |
| `Entity:RequestRefreshUI` | Entity:RequestRefreshUI() |  |
| `Entity:SetAmbientSound` | Entity:SetAmbientSound(paramTableDetail,paramTableRumble) |  |
| `Entity:SetCollisionShape` | Entity:SetCollisionShape(['Box'\|'Sphere'\|'None'], centerX, Y, Z, size) -- size is radius for sphere, x,y,z extent for box |  |
| `Entity:SetDrawScale` | Entity:SetDrawScale(size): Change mesh scale on the fly |  |
| `Entity:SetHealth` | Entity:SetHealth(instigator,health) |  |
| `Entity:SetIntelRadius` | SetRadius(type,radius) |  |
| `Entity:SetMaxHealth` | Entity:SetMaxHealth(maxhealth) |  |
| `Entity:SetMesh` | Entity:SetMesh(meshBp, bool keepActor): Change mesh on the fly |  |
| `Entity:SetOrientation` | Entity:SetOrientation(orientation, immediately ) |  |
| `Entity:SetParentOffset` | Entity:SetParentOffset(vector) |  |
| `Entity:SetPosition` | Entity:SetPosition(vector,[immediate]) |  |
| `Entity:SetScale` | Entity:SetScale(s) or Entity:SetScale(sx,sy,sz) |  |
| `Entity:SetVizToAllies` | SetVizToAllies(type) |  |
| `Entity:SetVizToEnemies` | SetVizToEnemies(type) |  |
| `Entity:SetVizToFocusPlayer` | SetVizToFocusPlayer(type) |  |
| `Entity:SetVizToNeutrals` | SetVizToNeutrals(type) |  |
| `Entity:ShakeCamera` | Entity:ShakeCamera(radius, max, min, duration) Shake the camera. This is a method of entities rather than a global function because it takes the position of the entity as the epicenter where it shakes more. radius - distance from epicenter at which shaking falls off to 'min' max - size of shaking in world units, when looking at epicenter min - size of shaking in world units, when at 'radius' distance or farther duration - length of time to shake for, in seconds |  |
| `Entity:SinkAway` | Entity:SinkAway(vy) -- sink into the ground |  |

## IAniManipulator

| Function | Help | Added |
|---|---|---|
| `IAniManipulator:Destroy` | Manipulator:Destroy() -- destroy a manipulator. |  |
| `IAniManipulator:Disable` | Manipulator:Disable() -- disable a manipulator. This immediately removes it from the bone computation, which may result in the bone's position snapping. |  |
| `IAniManipulator:Enable` | Manipulator:Enable() -- enable a manipulator. Manipulators start out enabled so you only need this after calling Disable(). |  |
| `IAniManipulator:SetPrecedence` | Manipulator:SetPrecedence(integer) -- change the precedence of this manipulator. Manipulators with higher precedence run first. |  |

## IEffect

| Function | Help | Added |
|---|---|---|
| `IEffect:Destroy` | Effect:Destroy() |  |
| `IEffect:OffsetEmitter` | Effect:OffsetEmitter(x,y,z) |  |
| `IEffect:ResizeEmitterCurve` | Effect:ResizeEmitterCurve(parameter, time_in_ticks)Resize the emitter curve to the number of ticks passed in. This is so if we change the lifetime of the emitter we can rescale some of the curves to match if needed. Arguably this should happen automatically to all curves but the original design was screwed up. returns the effect so you can chain calls like: effect:SetEmitterParam('x',1):ScaleEmitter(3.7) |  |
| `IEffect:ScaleEmitter` | effect:ScaleEmitter(param, scale) returns the effect so you can chain calls like: effect:SetEmitterParam('x',1):ScaleEmitter(3.7) |  |
| `IEffect:SetBeamParam` | effect:SetBeamParam('name', value) |  |
| `IEffect:SetEmitterCurveParam` | Effect:SetEmitterCurveParam(param_name, height, size) |  |
| `IEffect:SetEmitterParam` | effect:SetEmitterParam('name', value)returns the effect so you can chain calls like: effect:SetEmitterParam('x',1):ScaleEmitter(3.7) |  |

## MotorFallDown

| Function | Help | Added |
|---|---|---|
| `MotorFallDown:Whack` | MotorFallDown:Whack(nx,ny,nz,f,dobreak) |  |

## Projectile

| Function | Help | Added |
|---|---|---|
| `Projectile:ChangeDetonateAboveHeight` | Change the detonate above height for the projectile |  |
| `Projectile:ChangeDetonateBelowHeight` | Change the detonate below height for the projectile |  |
| `Projectile:ChangeMaxZigZag` | Change the amount of zig zag |  |
| `Projectile:ChangeZigZagFrequency` | Change the frequency of the zig zag |  |
| `Projectile:CreateChildProjectile` | Projectile:CreateChildProjectile(blueprint) |  |
| `Projectile:GetCurrentSpeed` | Projectile:GetCurrentSpeed() -&gt; val |  |
| `Projectile:GetCurrentTargetPosition` | Projectile:GetCurrentTargetPosition() |  |
| `Projectile:GetCurrentTargetPositionXYZ` | x, y, z = Projectile:GetCurrentTargetPositionXYZ |  |
| `Projectile:GetLauncher` | Get who launched this projectile |  |
| `Projectile:GetMaxZigZag` | zigzag = Projectile:GetMaxZigZag() |  |
| `Projectile:GetTrackingTarget` | Projectile:GetTrackingTarget() |  |
| `Projectile:GetVelocity` | Projectile:GetVelocity() -&gt; x,y,z |  |
| `Projectile:GetZigZagFrequency` | frequency = Projectile:GetZigZagFrequency() |  |
| `Projectile:SetAcceleration` | CSlideManipulator:SetAcceleration(acc) |  |
| `Projectile:SetBallisticAcceleration` | Invalid number of arguments to Projectile:SetAccelerationVector(), wanted 1, 2, or 4 but got %d |  |
| `Projectile:SetCollideEntity` | Projectile:SetCollideEntity(onoff) |  |
| `Projectile:SetCollideSurface` | Projectile:SetCollideSurface(onoff) |  |
| `Projectile:SetCollision` | Projectile:SetCollision(onoff) |  |
| `Projectile:SetDamage` | Projectile:SetDamage(amount, radius) -- change how much damage this projectile will do. Either amount or radius can be nil to leave unchanged. |  |
| `Projectile:SetDestroyOnWater` | Projectile:SetDestroyOnWater(flag) |  |
| `Projectile:SetLifetime` | Projectile:SetLifetime(seconds) |  |
| `Projectile:SetLocalAngularVelocity` | Projectile:SetLocalAngularVelocity(x,y,z) |  |
| `Projectile:SetMaxSpeed` | Projectile:SetMaxSpeed(speed) |  |
| `Projectile:SetNewTarget` | Projectile:SetNewTarget( entity ) |  |
| `Projectile:SetNewTargetGround` | Projectile:SetNewTargetGround( location ) |  |
| `Projectile:SetNewTargetGroundXYZ` | Projectile:SetNewTargetGroundXYZ(x, y, z) |  |
| `Projectile:SetScaleVelocity` | Projectile:SetScaleVelocity(vs) or Projectile:SetScaleVelocity(vsx, vsy, vsz) |  |
| `Projectile:SetStayUpright` | Projectile:SetStayUpright(truefalse) |  |
| `Projectile:SetTurnRate` | Projectile:SetTurnRate(radians_per_second) |  |
| `Projectile:SetVelocity` | Projectile:SetVelocity(speed) or Projectile:SetVelocity(vx,vy,vz) |  |
| `Projectile:SetVelocityAlign` | Projectile:SetVelocityAlign(truefalse) |  |
| `Projectile:SetVelocityRandomUpVector` | SetVelocityRandomUpVector(self) |  |
| `Projectile:StayUnderwater` | Projectile:StayUnderwater(onoff) |  |
| `Projectile:TrackTarget` | Projectile:TrackTarget(onoff) |  |

## Prop

| Function | Help | Added |
|---|---|---|
| `Prop:AddBoundedProp` | Prop:AddBoundedProp(priority) |  |

## ReconBlip

| Function | Help | Added |
|---|---|---|
| `ReconBlip:GetBlueprint` | blueprint = ReconBlip:GetBlueprint() |  |
| `ReconBlip:GetSource` | unit = ReconBlip:GetSource() |  |
| `ReconBlip:IsKnownFake` | bool = ReconBlip:IsKnownFake() |  |
| `ReconBlip:IsMaybeDead` | bool = ReconBlip:IsMaybeDead() |  |
| `ReconBlip:IsOnOmni` | bool = ReconBlip:IsOnOmni() |  |
| `ReconBlip:IsOnRadar` | bool = ReconBlip:IsOnRadar() |  |
| `ReconBlip:IsOnSonar` | bool = ReconBlip:IsOnSonar() |  |
| `ReconBlip:IsSeenEver` | bool = ReconBlip:IsSeenEver() |  |
| `ReconBlip:IsSeenNow` | bool = ReconBlip:IsSeenNow() |  |

## Unit

| Function | Help | Added |
|---|---|---|
| `Unit:AddBuildRestriction` | Disallow building of these categories for this unit |  |
| `Unit:AddCommandCap` | unit:AddCommandCap(capName) -- Add a command cap to a unit. |  |
| `Unit:AddToggleCap` | unit:AddToggleCap(capName) -- Add a toggle cap to a unit. |  |
| `Unit:AddUnitToStorage` | Unit:AddUnitToStorage( storedUnit ) |  |
| `Unit:AlterArmor` | Unit:AlterArmor(damageTypeName, multiplier) |  |
| `Unit:CalculateWorldPositionFromRelative` | Calculate the desired world position from the supplied relative vector from the center of the unit |  |
| `Unit:CanBuild` | CanBuild(self, blueprint |  |
| `Unit:CanPathTo` | See if the unit can path to the goal |  |
| `Unit:CanPathToRect` | See if the unit can path to the goal rectangle |  |
| `Unit:ClearFocusEntity` | ClearFocusEntity(self) |  |
| `Unit:EnableManipulators` | Unit:EnableManipulators([string boneName \| int boneIndex], bool Enable) |  |
| `Unit:ForceAltFootprint` |  |  |
| `Unit:GetArmorMult` | mult = Unit:GetArmorMult(damageTypeName) |  |
| `Unit:GetAttacker` | GetAttacker() - get the tactical attack manager object of this unit |  |
| `Unit:GetBlip` | blip = GetBlip(armyIndex) - returns a blip (if any) that the given army has for the unit |  |
| `Unit:GetBuildRate` | unit:GetBuildRate() -- returns the build rate of a unit: what fraction of target unit it builds per second. |  |
| `Unit:GetCargo` | GetCargo(self) |  |
| `Unit:GetCommandQueue` | Unit:GetCommandQueue() |  |
| `Unit:GetConsumptionPerSecondEnergy` | Get the consumption of energy of the unit |  |
| `Unit:GetConsumptionPerSecondMass` | Get the consumption of mass of the unit |  |
| `Unit:GetCurrentLayer` | GetUnitId(self) |  |
| `Unit:GetCurrentMoveLocation` | Unit:GetCurrentMoveLocation() |  |
| `Unit:GetFireState` | Get the fire state for the unit |  |
| `Unit:GetFocusUnit` | GetFocusUnit(self) |  |
| `Unit:GetFuelRatio` | Get the fuel ratio |  |
| `Unit:GetFuelUseTime` | Get the fuel use time |  |
| `Unit:GetGuardedUnit` | Unit:GetGuardedUnit() |  |
| `Unit:GetGuards` | Unit:GetGuards() |  |
| `Unit:GetHealth` | GetHealth(self) |  |
| `Unit:GetNavigator` | GetNavigator() - get the navigator object of this unit |  |
| `Unit:GetNukeSiloAmmoCount` | Unit:GetNukeSiloAmmoCount() |  |
| `Unit:GetNumBuildOrders` | Get number of factory/engineer build orders that fit in the specified category |  |
| `Unit:GetProductionPerSecondEnergy` | Get the production of energy of the unit |  |
| `Unit:GetProductionPerSecondMass` | Get the production of mass of the unit |  |
| `Unit:GetRallyPoint` | Get the rally point for the factory |  |
| `Unit:GetResourceConsumed` | Return the fraction of requested resources this unit consumed last tick. Normally 1, but can be fractional if economy is struggling. |  |
| `Unit:GetScriptBit` | Get the current toggle state of the script bit that matches the string |  |
| `Unit:GetShieldRatio` | Get the shield ratio |  |
| `Unit:GetStat` | GetStat(Name[,defaultVal]) |  |
| `Unit:GetTacticalSiloAmmoCount` | Unit:GetTacticalSiloAmmoCount() |  |
| `Unit:GetTargetEntity` | Return our target unit if we have one |  |
| `Unit:GetTransportFerryBeacon` | Unit:GetTransportFerryBeacon() |  |
| `Unit:GetUnitId` | GetUnitId(self) |  |
| `Unit:GetVelocity` | GetVelocity() -&gt; x,y,z |  |
| `Unit:GetWeapon` | GetWeapon(self,index) -- return the index'th weapon of this unit. Index must be between 1 and self:GetWeaponCount(), inclusive. |  |
| `Unit:GetWeaponCount` | GetWeaponCount(self) -- return the number of weapons on this unit. Note that dummy weapons are not included in the count, so this may differ from the number of weapons defined in the unit's blueprint. |  |
| `Unit:GetWorkProgress` | GetWorkProgress() |  |
| `Unit:GiveNukeSiloAmmo` | Unit:GiveNukeSiloAmmo(num) |  |
| `Unit:GiveTacticalSiloAmmo` | Unit:GiveTacticalSiloAmmo(num) |  |
| `Unit:HasMeleeSpaceAroundTarget` | Unit:HasMeleeSpaceAroundTarget(target) |  |
| `Unit:HasValidTeleportDest` | Unit:HasValidTeleportDest() |  |
| `Unit:HideBone` | HideBone(self,bone,affectChildren) |  |
| `Unit:IsBeingBuilt` | Unit:IsBeingBuilt() |  |
| `Unit:IsCapturable` | Returns if this unit can be captured or not |  |
| `Unit:IsIdleState` | IsIdleState(unit) |  |
| `Unit:IsMobile` | bool IsMobile() - Is this a mobile unit? |  |
| `Unit:IsMoving` | bool IsMoving() - Is this unit moving? |  |
| `Unit:IsOverchargePaused` | Returns if this unit has its overcharge paused |  |
| `Unit:IsPaused` | Unit:IsPaused() |  |
| `Unit:IsStunned` | IsStunned(unit) |  |
| `Unit:IsUnitState` | IsUnitState(unit, stateName) |  |
| `Unit:IsValidTarget` | bool = IsValidTarget(self) |  |
| `Unit:KillManipulator` | Kill a specific manipulator held by a script object |  |
| `Unit:KillManipulators` | Unit:KillManipulators([boneName\|boneIndex]) |  |
| `Unit:MeleeWarpAdjacentToTarget` | Unit:MeleeWarpAdjacentToTarget(target) |  |
| `Unit:PrintCommandQueue` | Unit:PrintCommandQueue() |  |
| `Unit:RecoilImpulse` | RecoilImpulse(self, x, y, z) |  |
| `Unit:RemoveBuildRestriction` | Allow building of categories for this unit |  |
| `Unit:RemoveCommandCap` | unit:RemoveCommandCap(capName) -- Remove a command cap to a unit. |  |
| `Unit:RemoveNukeSiloAmmo` | Unit:RemoveNukeSiloAmmo(num) |  |
| `Unit:RemoveTacticalSiloAmmo` | Unit:RemoveTacticalSiloAmmo(num) |  |
| `Unit:RemoveToggleCap` | unit:RemoveToggleCap(capName) -- Remove a toggle cap to a unit. |  |
| `Unit:RestoreBuildRestrictions` | Restore buildable categories to that as defined in the blueprint |  |
| `Unit:RestoreCommandCaps` | Restore the command caps of the unit back to blueprint spec. |  |
| `Unit:RestoreToggleCaps` | Restore the toggle caps of the unit back to blueprint spec. |  |
| `Unit:RevertCollisionShape` | Revert the collision shape to the blueprint spec |  |
| `Unit:RevertElevation` | Revert the elevation of the unit back to the blueperint spec |  |
| `Unit:RevertRegenRate` | Restore regen rate of the unit back to blueprint spec. |  |
| `Unit:ScaleGetBuiltEmitter` | ScaleGetBuiltEmitter(self, emitter) |  |
| `Unit:SetAccMult` | Set the acceleration multiplier of the unit |  |
| `Unit:SetAutoMode` | Set auto silo build mode to on/off |  |
| `Unit:SetBlockCommandQueue` | SetBlockCommandQueue(unit, flag) |  |
| `Unit:SetBreakOffDistanceMult` | Set the break off distance multiplier of the unit |  |
| `Unit:SetBreakOffTriggerMult` | Set the break off trigger multiplier of the unit |  |
| `Unit:SetBuildRate` | unit:SetBuildRate(frac) -- Set the build rate of a unit: what fraction of target unit it builds per second. |  |
| `Unit:SetBusy` | SetBusy(unit, flag) |  |
| `Unit:SetCapturable` | Set if this unit can be captured or not. |  |
| `Unit:SetConsumptionActive` | Unit:SetConsumptionActive(flag) |  |
| `Unit:SetConsumptionPerSecondEnergy` | unit:SetConsumptionPerSecondEnergy(value) -- Set the consumption of energy of a unit |  |
| `Unit:SetConsumptionPerSecondMass` | Set the consumption of mass of the unit |  |
| `Unit:SetCreator` | Set the creator for this unit |  |
| `Unit:SetCustomName` | Unit:SetCustomName(name) |  |
| `Unit:SetDoNotTarget` | SetDoNotTarget(unit, flag) |  |
| `Unit:SetElevation` | Set the elevation of the unit |  |
| `Unit:SetFireState` | Set a specific fire state for the retaliation state of the unit |  |
| `Unit:SetFocusEntity` | SetFocusUnit(self, focus) |  |
| `Unit:SetFuelRatio` | Set the fuel ratio |  |
| `Unit:SetFuelUseTime` | Set the fuel use time |  |
| `Unit:SetImmobile` | SetImmobile(unit, flag) |  |
| `Unit:SetIsValidTarget` | SetIsValidTarget(self,bool) |  |
| `Unit:SetOverchargePaused` | Set if this unit has an overcharge pasued. |  |
| `Unit:SetPaused` | Unit:SetPaused() |  |
| `Unit:SetProductionActive` | Unit:SetProductionActive(flag) |  |
| `Unit:SetProductionPerSecondEnergy` | Set the production of energy of the unit |  |
| `Unit:SetProductionPerSecondMass` | Set the production of mass of the unit |  |
| `Unit:SetReclaimable` | Set if this unit can be reclaimed or not. |  |
| `Unit:SetRegenRate` | unit:SetRegenRate(rate) -- Set the regen rate of a unit. |  |
| `Unit:SetScriptBit` | Set the script bit that matches the string to the desired state |  |
| `Unit:SetShieldRatio` | Set the shield ratio |  |
| `Unit:SetSpeedMult` | Set the speed multiplier of the unit |  |
| `Unit:SetStat` | SetStat(Name, Value) |  |
| `Unit:SetStrategicUnderlay` | SetStrategicUnderlay(icon) |  |
| `Unit:SetStunned` | SetStunned(unit, time) |  |
| `Unit:SetTurnMult` | Set the turn multiplier of the unit |  |
| `Unit:SetUnitState` | SetUnitState(name, bool) |  |
| `Unit:SetUnSelectable` | SetUnSelectable(unit, flag) |  |
| `Unit:SetWorkProgress` | SetWorkProgress(float) |  |
| `Unit:ShowBone` | ShowBone(self,bone,affectChildren) |  |
| `Unit:StopSiloBuild` | StopSiloBuild(unit) |  |
| `Unit:TestCommandCaps` | Test if a unit has this specified set to true in the blueprint spec. |  |
| `Unit:TestToggleCaps` | Test if a unit has this specified set to true in the blueprint spec. |  |
| `Unit:ToggleFireState` | Toggle the fire state for the retaliation state of the unit |  |
| `Unit:ToggleScriptBit` | Toggle the script bit that matches the string |  |
| `Unit:TransportDetachAllUnits` | DetachAllUnits(self,destroySomeUnits) |  |
| `Unit:TransportHasAvailableStorage` | TransportHasAvailableStorage(self) |  |
| `Unit:TransportHasSpaceFor` | TransportHasSpaceFor(self,target) |  |

## UnitWeapon

| Function | Help | Added |
|---|---|---|
| `UnitWeapon:BeenDestroyed` | UnitWeapon:BeenDestroyed() |  |
| `UnitWeapon:CanFire` | UnitWeapon:CanFire() |  |
| `UnitWeapon:ChangeDamage` | UnitWeapon:ChangeDamage(value) |  |
| `UnitWeapon:ChangeDamageRadius` | UnitWeapon:ChangeDamageRadius(value) |  |
| `UnitWeapon:ChangeDamageType` | UnitWeapon:ChangeDamageType(typeName) |  |
| `UnitWeapon:ChangeFiringTolerance` | UnitWeapon:ChangeFiringTolerance(value) |  |
| `UnitWeapon:ChangeMaxHeightDiff` | UnitWeapon:ChangeMaxHeightDiff(value) |  |
| `UnitWeapon:ChangeMaxRadius` | UnitWeapon:ChangeMaxRadius(value) |  |
| `UnitWeapon:ChangeMinRadius` | UnitWeapon:ChangeMinRadius(value) |  |
| `UnitWeapon:ChangeProjectileBlueprint` | Change the projectile blueprint of a weapon |  |
| `UnitWeapon:ChangeRateOfFire` | UnitWeapon:ChangeRateOfFire(value) |  |
| `UnitWeapon:CreateProjectile` | UnitWeapon:CreateProjectile(muzzlebone) |  |
| `UnitWeapon:DoInstaHit` | UnitWeapon:DoInstaHit(bone, r,g,b, glow, width, texture, lifetime) |  |
| `UnitWeapon:FireWeapon` | bool = UnitWeapon:FireWeapon() |  |
| `UnitWeapon:GetBlueprint` | blueprint = UnitWeapon:GetBlueprint() |  |
| `UnitWeapon:GetCurrentTarget` | UnitWeapon:GetCurrentTarget() |  |
| `UnitWeapon:GetCurrentTargetPos` | UnitWeapon:GetCurrentTargetPos() |  |
| `UnitWeapon:GetFireClockPct` | Get the firing clock percent (0 - 1) |  |
| `UnitWeapon:GetFiringRandomness` | Get the firing randomness |  |
| `UnitWeapon:GetProjectileBlueprint` | blueprint = UnitWeapon:GetProjectileBlueprint() |  |
| `UnitWeapon:IsFireControl` | UnitWeapon:IsFireControl(label) |  |
| `UnitWeapon:PlaySound` | UnitWeapon:PlaySound(weapon,ParamTable) |  |
| `UnitWeapon:ResetTarget` | UnitWeapon:ResetTarget() |  |
| `UnitWeapon:SetEnabled` | UnitWeapon:SetEnabled(enabled) |  |
| `UnitWeapon:SetFireControl` | UnitWeapon:SetFireControl(label) |  |
| `UnitWeapon:SetFireTargetLayerCaps` | UnitWeapon:SetFireTargetLayerCaps(mask) |  |
| `UnitWeapon:SetFiringRandomness` | Set the firing randomness |  |
| `UnitWeapon:SetTargetEntity` | UnitWeapon:SetTarget(entity) |  |
| `UnitWeapon:SetTargetGround` | UnitWeapon:SetTarget(location) |  |
| `UnitWeapon:SetTargetingPriorities` | Set the targeting priorities for the unit |  |
| `UnitWeapon:SetWeaponBusy` | UnitWeapon:SetWeaponBusy(busy) | next release |
| `UnitWeapon:TransferTarget` | Transfer target from 1 weapon to another |  |
| `UnitWeapon:WeaponHasTarget` | bool = UnitWeapon:HasTarget() |  |
