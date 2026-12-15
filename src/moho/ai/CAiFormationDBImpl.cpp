// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/CUnitCommand.h"
#include "moho/ai/CAiFormationDBImpl.h"

#include <cstddef>
#include <cstdint>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/reflection/SerializationError.h"
#include "lua/LuaObject.h"
#include "lua/LuaTableIterator.h"
#include "moho/ai/CAiFormationInstance.h"
#include "moho/lua/CScrLuaObjectFactory.h"
#include "moho/resource/blueprints/RUnitBlueprint.h"
#include "moho/unit/core/Unit.h"
#include "moho/entity/Entity.h"
#include "moho/sim/Sim.h"

using namespace moho;

namespace
{

  [[nodiscard]] gpg::RRef MakeSimRef(
    Sim* sim
  )
  {
    gpg::RRef out{};
    gpg::RType* const staticType = gpg::RTypeOf<Sim>();
    out.mObj = nullptr;
    out.mType = staticType;
    if (!sim || !staticType) {
      out.mObj = sim;
      return out;
    }

    gpg::RType* const dynamicType = gpg::LookupRType(typeid(*sim));
    std::int32_t baseOffset = 0;
    const bool isDerived = dynamicType != nullptr && dynamicType->IsDerivedFrom(staticType, &baseOffset);
    if (!isDerived) {
      out.mObj = sim;
      out.mType = dynamicType ? dynamicType : staticType;
      return out;
    }

    out.mObj = gpg::CompleteObject(sim, baseOffset);
    out.mType = dynamicType;
    return out;
  }

  [[nodiscard]] Sim* ReadPointerSim(
    gpg::ReadArchive* const archive,
    const gpg::RRef& ownerRef
  )
  {
    const gpg::TrackedPointerInfo& tracked = gpg::ReadRawPointer(archive, ownerRef);
    if (!tracked.object) {
      return nullptr;
    }

    gpg::RType* const expectedType = gpg::RTypeOf<Sim>();
    if (!expectedType || !tracked.type) {
      return static_cast<Sim*>(tracked.object);
    }

    gpg::RRef source{};
    source.mObj = tracked.object;
    source.mType = tracked.type;
    const gpg::RRef upcast = gpg::REF_UpcastPtr(source, expectedType);
    if (upcast.mObj) {
      return static_cast<Sim*>(upcast.mObj);
    }

    const char* const expected = expectedType->GetName();
    const char* const actual = source.GetTypeName();
    const fa::string message = gpg::STR_Printf(
      "Error detected in archive: expected a pointer to an object of type \"%s\" but got an object of type \"%s\" "
      "instead",
      expected ? expected : "Sim",
      actual ? actual : "null"
    );
    throw gpg::SerializationError(message.c_str());
  }

  void WritePointerSim(
    gpg::WriteArchive* const archive,
    Sim* const sim,
    const gpg::RRef& ownerRef
  )
  {
    const gpg::RRef objectRef = MakeSimRef(sim);
    gpg::WriteRawPointer(archive, objectRef, gpg::TrackedPointerState::Unowned, ownerRef);
  }

  constexpr const char* kFormationModulePath = "/lua/formations.lua";
  constexpr const char* kFormationBuckets[] = {
    "SurfaceFormations",
    "AirFormations",
  };
  constexpr const char* kPickBestFinalFormationIndexName = "PickBestFinalFormationIndex";
  constexpr int kFormationBucketCount = static_cast<int>(sizeof(kFormationBuckets) / sizeof(kFormationBuckets[0]));

  /// Distinct from `kFormationBuckets`: `PickBestTravelFormationIndex` (Lua)
  /// takes a per-type name string covering all three `EFormationType` values,
  /// including a dedicated "Combo" name for `Mixed`, unlike the two-entry
  /// script-bucket table the other `FORMATION_*` helpers clamp into.
  constexpr const char* kFormationTravelTypeNames[] = {
    "SurfaceFormations",
    "AirFormations",
    "ComboFormations",
  };
  constexpr const char* kPickBestTravelFormationIndexName = "PickBestTravelFormationIndex";

  [[nodiscard]] int ToFormationBucketIndex(
    const EFormationType type
  )
  {
    const int bucket = static_cast<int>(type);
    if (bucket < 0 || bucket >= kFormationBucketCount) {
      return 0;
    }
    return bucket;
  }

  /**
   * The formation bucket of a unit set: Surface when no unit flies, Air when every unit does, Mixed otherwise. Each
   * entry is the unit's `Entity`, so the unit is its `-8` downcast.
   */
  [[nodiscard]] int ResolveFormationBucketTypeFromUnitSet(
    const moho::EntitySetTemplate<moho::Unit>* const unitSet
  )
  {
    if (unitSet == nullptr) {
      return 0;
    }

    const auto& entries = unitSet->mVec;
    if (entries.empty()) {
      return 0;
    }

    bool hasAirBucket = false;
    bool hasNonAirBucket = false;

    for (const moho::Entity* const entry : entries) {
      const moho::Unit* const unit = static_cast<const moho::Unit*>(entry);
      const moho::RUnitBlueprint* const blueprint = (unit != nullptr) ? unit->GetBlueprint() : nullptr;

      if (blueprint != nullptr && blueprint->Physics.MotionType == moho::RULEUMT_Air) {
        hasAirBucket = true;
      } else {
        hasNonAirBucket = true;
      }
    }

    if (!hasAirBucket) {
      return 0;
    }

    return hasNonAirBucket ? 2 : 1;
  }

} // namespace

/**
 * Loads `/lua/formations.lua`, resolves the selected formation bucket table,
 * and returns the number of scripts in that bucket.
 */
unsigned int moho::FORMATION_GetNumScripts(
  LuaPlus::LuaState* const state,
  const EFormationType formationType
)
{
  fa::string bucketName{kFormationBuckets[ToFormationBucketIndex(formationType)]};

  LuaPlus::LuaObject module = SCR_ImportLuaModule(state, kFormationModulePath);
  if (module.IsNil()) {
    gpg::Warnf("can't load the formations module -- no formations for you.");
    return 0;
  }

  LuaPlus::LuaObject scripts = module.GetByName(bucketName.c_str());
  if (!scripts.IsTable()) {
    gpg::Warnf("The formations module didn't define formations.  Hmm Odd?");
    return 0;
  }

  return static_cast<unsigned int>(scripts.GetN());
}

/**
 * Loads `/lua/formations.lua`, resolves the selected formation bucket table,
 * and returns the script-name string for the requested index.
 */
const char* moho::FORMATION_GetScriptName(
  LuaPlus::LuaState* const state,
  const int scriptIndex,
  const EFormationType formationType
)
{
  if (!state) {
    return nullptr;
  }

  fa::string bucketName{kFormationBuckets[ToFormationBucketIndex(formationType)]};

  LuaPlus::LuaObject module = SCR_ImportLuaModule(state, kFormationModulePath);
  if (module.IsNil()) {
    gpg::Warnf("can't load the formations module -- no formations for you.");
    return nullptr;
  }

  LuaPlus::LuaObject scripts = module.GetByName(bucketName.c_str());
  if (!scripts.IsTable()) {
    gpg::Warnf("The formations module didn't define formations.  Hmm Odd?");
    return nullptr;
  }

  const int scriptCount = scripts.GetN();
  const int luaIndex = (scriptIndex >= scriptCount) ? 1 : (scriptIndex + 1);
  LuaPlus::LuaObject scriptObject = scripts.GetByIndex(luaIndex);
  return scriptObject.GetString();
}

/**
 * Loads `/lua/formations.lua`, resolves the selected formation bucket table, and returns the zero-based index of the
 * requested script name (or `-1` if not present).
 */
int moho::FORMATION_GetScriptIndex(
  LuaPlus::LuaState* const state,
  const gpg::StrArg scriptName,
  const EFormationType formationType
)
{
  fa::string bucketName{kFormationBuckets[ToFormationBucketIndex(formationType)]};

  LuaPlus::LuaObject module = SCR_ImportLuaModule(state, kFormationModulePath);
  if (module.IsNil()) {
    gpg::Warnf("Couldn't load the formations module -- no formations for you.");
    return 0;
  }

  LuaPlus::LuaObject scripts = module.GetByName(bucketName.c_str());
  if (!scripts.IsTable()) {
    gpg::Warnf("The formations module didn't define formations.  Hmm Odd?");
    return 0;
  }

  const int scriptCount = scripts.GetN();
  for (int luaIndex = 1; luaIndex <= scriptCount; ++luaIndex) {
    LuaPlus::LuaObject scriptObj = scripts.GetByIndex(luaIndex);
    if (!scriptObj.IsString()) {
      continue;
    }

    const char* const candidate = scriptObj.GetString();
    if (gpg::STR_EqualsNoCase(candidate, scriptName)) {
      return luaIndex - 1;
    }
  }

  return -1;
}

/**
 * Calls `/lua/formations.lua`::`PickBestTravelFormationIndex(formationTypeName, dist)` and returns the chosen
 * travel-formation index (or `0` on import/lookup/call failure).
 */
int moho::FORMATION_PickTravelFormation(
  LuaPlus::LuaState* const state,
  const EFormationType formationType,
  const float dist
)
{
  LuaPlus::LuaObject formationTypeArg;
  formationTypeArg.AssignString(state, kFormationTravelTypeNames[static_cast<int>(formationType)]);

  LuaPlus::LuaObject distArg;
  distArg.AssignNumber(state, dist);

  LuaPlus::LuaObject module = SCR_ImportLuaModule(state, kFormationModulePath);
  if (!module.IsTable()) {
    return 0;
  }

  LuaPlus::LuaObject pickTravelFn = module.GetByName(kPickBestTravelFormationIndexName);
  if (!pickTravelFn.IsFunction()) {
    return 0;
  }

  lua_State* const rawState = state->m_state;
  const int savedTop = lua_gettop(rawState);

  pickTravelFn.PushStack(rawState);
  formationTypeArg.PushStack(rawState);
  distArg.PushStack(rawState);
  if (LuaCallProtected(rawState, 2, 1) != 0) {
    lua_settop(rawState, savedTop);
    return 0;
  }

  const LuaPlus::LuaStackObject resultSlot(state, -1);
  const LuaPlus::LuaObject result(resultSlot);
  const int travelFormationIndex = result.GetInteger();

  lua_settop(rawState, savedTop);
  return travelFormationIndex;
}

/**
 * Calls `/lua/formations.lua`::`PickBestFinalFormationIndex(formationType, radius)`
 * and returns the chosen formation index (or `0` on import/call failure).
 */
int moho::FORMATION_PickBestFormation(
  LuaPlus::LuaState* const state,
  const EFormationType formationType,
  const float radius
)
{
  LuaPlus::LuaObject formationTypeArg;
  formationTypeArg.AssignString(state, kFormationBuckets[ToFormationBucketIndex(formationType)]);

  LuaPlus::LuaObject radiusArg;
  radiusArg.AssignNumber(state, radius);

  LuaPlus::LuaObject module = SCR_ImportLuaModule(state, kFormationModulePath);
  if (!module.IsTable()) {
    return 0;
  }

  LuaPlus::LuaObject pickBestFn = module.GetByName(kPickBestFinalFormationIndexName);
  if (!pickBestFn.IsFunction()) {
    return 0;
  }

  lua_State* const rawState = state->m_state;
  const int savedTop = lua_gettop(rawState);

  pickBestFn.PushStack(rawState);
  formationTypeArg.PushStack(rawState);
  radiusArg.PushStack(rawState);
  if (LuaCallProtected(rawState, 2, 1) != 0) {
    lua_settop(rawState, savedTop);
    return 0;
  }

  const LuaPlus::LuaStackObject resultSlot(state, -1);
  const LuaPlus::LuaObject result(resultSlot);
  const int bestIndex = result.GetInteger();

  lua_settop(rawState, savedTop);
  return bestIndex;
}

/**
 * Releases each slot's category word lane and rebinds it to the inline run: `if (words.start != words.origin) {
 * delete[] words.start; words.start = words.origin; words.capacity = *words.origin; } words.finish = words.start;`
 */
void moho::ReleaseFormationScriptSlotCategoryStorage(
  SFormationScriptSlot* const first,
  SFormationScriptSlot* const last
) noexcept
{
  for (SFormationScriptSlot* slot = first; slot != last; ++slot) {
    slot->mCategory.mBits.mWords.ResetStorageToInline();
  }
}

moho::SFormationScriptResult::~SFormationScriptResult()
{
  ReleaseFormationScriptSlotCategoryStorage(mObjs.begin(), mObjs.end());
  mObjs.ResetStorageToInline();
}

/**
 * Imports `/lua/formations.lua`, resolves `scriptName` in it, and calls it with the caller's table of unit Lua objects.
 * Every returned five-element tuple `{offsetX, offsetZ, category, weight, flag}` becomes one `SFormationScriptSlot`.
 */
moho::SFormationScriptResult moho::FORMATION_RunScript(
  LuaPlus::LuaState* const state,
  RRuleGameRules* const gameRules,
  const gpg::StrArg scriptName,
  const LuaPlus::LuaObject& unitTable
)
{
  SFormationScriptResult result{};

  // The module lookup is the plain SCR_Import lane, and a non-table result
  // returns an empty, unsuccessful descriptor *without* a warning - unlike the
  // four sibling FORMATION_* entry points.
  LuaPlus::LuaObject module = SCR_Import(state, kFormationModulePath);
  if (!module.IsTable()) {
    return result;
  }

  LuaPlus::LuaObject scriptFunc = module.GetByName(scriptName);
  if (!scriptFunc.IsFunction()) {
    gpg::Warnf("Could not find lua create formation function %s.", scriptName);
    return result;
  }

  lua_State* const rawState = state->m_state;
  const int savedTop = lua_gettop(rawState);

  scriptFunc.PushStack(state);
  unitTable.PushStack(state);
  if (LuaCallProtected(rawState, 1, 1) != 0) {
    const LuaPlus::LuaStackObject errorSlot(state, -1);
    gpg::Warnf("Formation script %s threw an error:\n%s", scriptName, errorSlot.GetString());
    lua_settop(rawState, savedTop);
    return result;
  }

  {
    const LuaPlus::LuaStackObject returnedSlot(state, -1);
    LuaPlus::LuaObject slotTable(returnedSlot);
    if (!slotTable.IsTable()) {
      gpg::Warnf("Formation script did not retuan a table!");
    } else {
      for (LuaPlus::LuaTableIterator entryIt(slotTable, 1); entryIt.IsValid(); entryIt.Next()) {
        LuaPlus::LuaObject entry = entryIt.GetValue();
        if (!entry.IsTable() || entry.GetCount() != 5) {
          gpg::Warnf("Error in the formation slot! Either not a table or num params != 5.");
          continue;
        }

        // The slot is seeded with the caller's rules pointer as the category
        // universe handle before anything else; the category read below then
        // overwrites it with the category's own.
        SFormationScriptSlot slot{};
        slot.mCategory.mUniverse.mRules = gameRules;

        slot.mOffset.x = static_cast<float>(entry[1].GetNumber());
        slot.mOffset.z = static_cast<float>(entry[2].GetNumber());

        const EntityCategorySet* const category = func_GetCObj_EntityCategory(entry[3]);
        slot.mCategory.mUniverse = category->mUniverse;
        slot.mCategory.mBits.mFirstWordIndex = category->mBits.mFirstWordIndex;
        // `gpg::fastvector_uint::cpy` over the word lanes only - the two
        // reserved dwords are deliberately not carried across.
        slot.mCategory.mBits.mWords = category->mBits.mWords;

        slot.mWeight = static_cast<float>(entry[4].GetNumber());
        result.mSuccess = entry[5].GetBoolean();

        result.mObjs.push_back(slot);
      }
    }
  }

  lua_settop(rawState, savedTop);
  return result;
}

/**
 * Initializes formation-DB runtime lanes, binds the concrete vtable, and
 * seeds inline storage for the formation-instance fastvector.
 */
CAiFormationDBImpl::CAiFormationDBImpl() noexcept
  : IAiFormationDB()
  , mSim(nullptr)
  , mFormInstances()
{}

/**
 * Resets inline-backed formation-instance storage before base teardown.
 */
CAiFormationDBImpl::~CAiFormationDBImpl()
{
  mFormInstances.ResetStorageToInline();
}

/**
 * Reads serialized formation DB members from archive lanes.
 */
void CAiFormationDBImpl::MemberDeserialize(
  gpg::ReadArchive* const archive
)
{
  gpg::RRef owner{};
  mSim = ReadPointerSim(archive, owner);

  gpg::RType* const vectorType = gpg::RTypeOf<gpg::fastvector<IFormationInstance*>>();
  gpg::RRef vectorOwner{};
  archive->Read(vectorType, &mFormInstances, vectorOwner);
}

/**
 * Writes serialized formation DB members to archive lanes.
 */
void CAiFormationDBImpl::MemberSerialize(
  gpg::WriteArchive* const archive
) const
{
  gpg::RRef owner{};
  WritePointerSim(archive, mSim, owner);

  gpg::RType* const vectorType = gpg::RTypeOf<gpg::fastvector<IFormationInstance*>>();
  gpg::RRef vectorOwner{};
  archive->Write(vectorType, &mFormInstances, vectorOwner);
}

void CAiFormationDBImpl::Update()
{
  for (CAiFormationInstance** it = mFormInstances.begin(); it != mFormInstances.end(); ++it) {
    (*it)->Update();
  }
}

void CAiFormationDBImpl::RemoveFormation(
  CAiFormationInstance* const formation
)
{
  CAiFormationInstance** begin = mFormInstances.begin();
  CAiFormationInstance** end = mFormInstances.end();
  for (CAiFormationInstance** it = begin; it != end; ++it) {
    if (*it != formation) {
      continue;
    }

    for (CAiFormationInstance **src = it + 1, **dst = it; src != end; ++src, ++dst) {
      *dst = *src;
    }

    const std::size_t newSize = static_cast<std::size_t>((end - begin) - 1);
    mFormInstances.SetSizeUnchecked(newSize);
    return;
  }
}

const char* CAiFormationDBImpl::GetScriptName(
  const int scriptIndex,
  const EntitySetTemplate<Unit>* const unitSet
)
{
  if (!mSim) {
    return nullptr;
  }

  const int resolvedBucket = ResolveFormationBucketTypeFromUnitSet(unitSet);
  return FORMATION_GetScriptName(mSim->GetLuaState(), scriptIndex, static_cast<EFormationType>(resolvedBucket));
}

int CAiFormationDBImpl::GetScriptIndex(
  const gpg::StrArg scriptName,
  const EntitySetTemplate<Unit>* const unitSet
)
{
  if (!mSim) {
    return 0;
  }

  const int resolvedBucket = ResolveFormationBucketTypeFromUnitSet(unitSet);
  return FORMATION_GetScriptIndex(mSim->GetLuaState(), scriptName, static_cast<EFormationType>(resolvedBucket));
}

/**
 * Turns every unit of the caller's set into a `WeakPtr<IUnit>` in a transient `fastvector_n<WeakPtr<IUnit>,4>` (and its
 * unlink). A null entry still pushes an empty pointer.
 */
CAiFormationInstance* CAiFormationDBImpl::NewFormation(
  const EntitySetTemplate<Unit>* const unitSet,
  const char* const scriptName,
  const SCoordsVec2* const formationCenter,
  const float orientX,
  const float orientY,
  const float orientZ,
  const float orientW,
  const int commandType
)
{
  gpg::fastvector_n<WeakPtr<IUnit>, 4> units;
  for (Entity* const entry : unitSet->mVec) {
    units.push_back(WeakPtr<IUnit>(static_cast<Unit*>(entry)));
  }

  // The by-value `moho::math::Quaternionf` argument spreads over four stack slots
  // in tuple (scalar-first) order; the caller-facing floats are its named
  // lanes, so it is reassembled here.
  const moho::math::Quaternionf orientation(orientW, orientX, orientY, orientZ);
  auto* const formation = new (std::nothrow) CAiFormationInstance(
    mSim,
    mSim->mRules,
    static_cast<EUnitCommandType>(commandType),
    mSim->mLuaState,
    units,
    scriptName,
    *formationCenter,
    orientation
  );

  CAiFormationInstance* formationForAppend = formation;
  mFormInstances.Append(formationForAppend);
  return formation;
}

namespace moho
{
  struct CAiFormationDBImplSerializer : gpg::SerSaveLoadHelper<CAiFormationDBImpl>
  {};
} // namespace moho

namespace
{
  moho::CAiFormationDBImplSerializer gCAiFormationDBImplSerializer;
} // namespace
