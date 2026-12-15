// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/misc/CEconomyEvent.h"
#include "moho/misc/EconomyRequestRelease.h"
#include "moho/lua/CScrLuaInitForm.h"
#include "gpg/core/reflection/Reflection.h"

#include <cstdint>
#include <cstdlib>
#include <new>
#include <stdexcept>
#include <typeinfo>
#include <type_traits>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/utils/Global.h"
#include "gpg/core/utils/Logging.h"
#include "legacy/exceptions/StdExcept.h"
#include "moho/lua/CScrLuaBinder.h"
#include "moho/lua/CScrLuaClassBinder.h"
#include "moho/lua/CScrLuaObjectFactory.h"
#include "moho/entity/Entity.h"
#include "moho/sim/CArmyImpl.h"
#include "moho/sim/CEconomy.h"
#include "moho/sim/CEconomy.h"
#include "moho/sim/Sim.h"
#include "moho/unit/core/Unit.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  constexpr const char* kCreateEconomyEventHelp = "CreateEconomyEvent";
  constexpr const char* kRemoveEconomyEventHelp = "RemoveEconomyEvent";
  constexpr const char* kEconomyEventIsDoneHelp = "EconomyEventIsDone";
  constexpr const char* kCreateEconomyEventLuaHelp = "event = CreateEconomyEvent(unit, energy, mass, timeInSeconds)";
  constexpr const char* kRemoveEconomyEventLuaHelp = "RemoveEconomyEvent(unit, event)";
  constexpr const char* kEconomyEventIsDoneLuaHelp = "bool = EconomyEventIsDone(event)";
  constexpr const char* kExpectedGameObjectError = "Expected a game object. (Did you call with '.' instead of ':'?)";
  constexpr const char* kDestroyedGameObjectError = "Game object has been destroyed";
  constexpr const char* kIncorrectGameObjectTypeError =
    "Incorrect type of game object.  (Did you call with '.' instead of ':'?)";

  /**
   * Resolves LuaPlus wrapper state from native Lua callback context.
   */
  [[nodiscard]] LuaPlus::LuaState* ResolveBindingState(
    lua_State* const luaContext
  ) noexcept
  {
    return luaContext ? luaContext->stateUserData : nullptr;
  }

  [[nodiscard]] gpg::RType* CachedCScriptObjectPointerType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::LookupRType(typeid(moho::CScriptObject*));
    }
    return cached;
  }

  struct TypeInfoRTypePair
  {
    const std::type_info* typeInfo;
    gpg::RType* rType;
  };

  struct TypeInfoCache3
  {
    bool initialized;
    TypeInfoRTypePair entries[3];
  };

  template <typename TObject>
  [[nodiscard]] gpg::RRef* BuildTypedRefWithCache(
    gpg::RRef* const outRef,
    TObject* const value,
    const std::type_info& declaredType,
    gpg::RType*& declaredTypeCache,
    TypeInfoCache3& cache
  )
  {
    if (outRef == nullptr) {
      return nullptr;
    }

    gpg::RType* declaredRuntimeType = declaredTypeCache;
    if (declaredRuntimeType == nullptr) {
      declaredRuntimeType = gpg::LookupRType(declaredType);
      declaredTypeCache = declaredRuntimeType;
    }

    const std::type_info* runtimeTypeInfo = &declaredType;
    if constexpr (std::is_polymorphic_v<TObject>) {
      if (value != nullptr) {
        runtimeTypeInfo = &typeid(*value);
      }
    }

    if (value == nullptr || (*runtimeTypeInfo == declaredType)) {
      outRef->mObj = value;
      outRef->mType = declaredRuntimeType;
      return outRef;
    }

    if (!cache.initialized) {
      cache.initialized = true;
      for (TypeInfoRTypePair& entry : cache.entries) {
        entry.typeInfo = nullptr;
        entry.rType = nullptr;
      }
    }

    int cacheSlot = 0;
    while (cacheSlot < 3) {
      const TypeInfoRTypePair& entry = cache.entries[cacheSlot];
      if (entry.typeInfo == runtimeTypeInfo || (entry.typeInfo && (*entry.typeInfo == *runtimeTypeInfo))) {
        break;
      }
      ++cacheSlot;
    }

    gpg::RType* runtimeType = nullptr;
    if (cacheSlot >= 3) {
      runtimeType = gpg::LookupRType(*runtimeTypeInfo);
      cacheSlot = 2;
    } else {
      runtimeType = cache.entries[cacheSlot].rType;
    }

    for (int slot = cacheSlot; slot > 0; --slot) {
      cache.entries[slot] = cache.entries[slot - 1];
    }

    cache.entries[0].typeInfo = runtimeTypeInfo;
    cache.entries[0].rType = runtimeType;

    std::int32_t baseOffset = 0;
    const bool isDerived = runtimeType->IsDerivedFrom(declaredRuntimeType, &baseOffset);
    GPG_ASSERT(isDerived);
    if (!isDerived) {
      outRef->mObj = value;
      outRef->mType = runtimeType;
      return outRef;
    }

    outRef->mObj = gpg::CompleteObject(value, baseOffset);
    outRef->mType = runtimeType;
    return outRef;
  }

  void IntrusiveLinkBefore(
    moho::TDatListItem<void, void>& node,
    moho::TDatListItem<void, void>& listHead
  )
  {
    node.ListLinkBefore(&listHead);
  }

  /**
   * Registers `CScriptEvent` as one reflected base lane for `CEconomyEvent`
   * at offset `+0x00`.
   */
  void AddCScriptEventBaseToCEconomyEventType(
    gpg::RType* typeInfo
  )
  {
    gpg::RType* const baseType = gpg::RTypeOf<moho::CScriptEvent>();
    gpg::RField baseField(baseType->GetName(), baseType, 0, 0, nullptr);
    typeInfo->AddBase(baseField);
  }

  /**
   * The reflected reference is assembled from the userdata HEADER, not read out of its payload. This fork carries the
   * `gpg::RType*` in `Udata::len`, and the value itself starts one header past the allocation.
   */
  [[nodiscard]] gpg::RRef ExtractUserDataSlotRef(
    const LuaPlus::LuaObject& userDataObject
  )
  {
    if (!userDataObject.IsUserData()) {
      return gpg::RRef{};
    }

    return userDataObject.GetUserData();
  }

  [[nodiscard]] moho::CScriptObject** GetScriptObjectSlotFromLuaObject(
    const LuaPlus::LuaObject& object
  )
  {
    LuaPlus::LuaObject payload(object);
    if (payload.IsTable()) {
      payload = moho::SCR_GetLuaTableField(payload.GetActiveState(), payload, "_c_object");
    }

    if (!payload.IsUserData()) {
      return nullptr;
    }

    const gpg::RRef userDataRef = ExtractUserDataSlotRef(payload);
    const gpg::RRef upcast = gpg::REF_UpcastPtr(userDataRef, CachedCScriptObjectPointerType());
    return static_cast<moho::CScriptObject**>(upcast.mObj);
  }

  [[noreturn]] void RaiseLuaError(
    LuaPlus::LuaState* state,
    const char* text
  )
  {
    lua_State* activeState = state ? state->GetActiveCState() : nullptr;
    if (!activeState && state) {
      activeState = state->GetCState();
    }
    luaL_error(activeState, "%s", text ? text : "<lua error>");
    std::abort();
  }

  template <typename TObject>
  [[nodiscard]] TObject* ResolveTypedGameObject(
    const LuaPlus::LuaObject& object,
    LuaPlus::LuaState* state,
    gpg::RType* expectedType
  )
  {
    moho::CScriptObject** const slot = GetScriptObjectSlotFromLuaObject(object);
    if (!slot) {
      RaiseLuaError(state, kExpectedGameObjectError);
    }

    moho::CScriptObject* const scriptObject = *slot;
    if (!scriptObject) {
      RaiseLuaError(state, kDestroyedGameObjectError);
    }

    const gpg::RRef sourceRef = moho::SCR_MakeScriptObjectRef(scriptObject);
    const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, expectedType);
    if (!upcast.mObj) {
      RaiseLuaError(state, kIncorrectGameObjectTypeError);
    }

    return static_cast<TObject*>(upcast.mObj);
  }

  [[nodiscard]] moho::Unit* ResolveUnitFromLuaObject(
    const LuaPlus::LuaObject& object,
    LuaPlus::LuaState* state
  )
  {
    (void)state;
    return moho::SCR_FromLua_Unit(object);
  }

  void RaiseLuaArgCountError(
    LuaPlus::LuaState* state,
    const char* helpName,
    const int expectedMin,
    const int expectedMax,
    const int actual
  )
  {
    luaL_error(
      state->GetActiveCState(),
      "%s\n  expected between %d and %d args, but got %d",
      helpName ? helpName : "<lua-func>",
      expectedMin,
      expectedMax,
      actual
    );
  }

  void RaiseLuaArgCountError(
    LuaPlus::LuaState* state,
    const char* helpName,
    const int expected,
    const int actual
  )
  {
    luaL_error(
      state->GetActiveCState(),
      "%s\n  expected %d args, but got %d",
      helpName ? helpName : "<lua-func>",
      expected,
      actual
    );
  }

  [[nodiscard]] float ReadLuaNumberOrError(
    LuaPlus::LuaState* state,
    const int index
  )
  {
    lua_State* const lstate = state->m_state;
    if (lua_type(lstate, index) != LUA_TNUMBER) {
      luaL_error(state->GetActiveCState(), "bad argument #%d (number expected)", index);
    }

    return static_cast<float>(lua_tonumber(lstate, index));
  }

  /**
   * Returns cached `CEconomyEvent` metatable object from Lua object-factory
   * storage.
   */
  [[nodiscard]] LuaPlus::LuaObject GetEconomyEventFactory(
    LuaPlus::LuaState* state
  )
  {
    if (!state) {
      return {};
    }
    return moho::CScrLuaMetatableFactory<moho::CEconomyEvent>::Instance().Get(state);
  }

  /**
   * Destroys and frees a heap-backed `LuaPlus::LuaObject` when the
   * CEconomyEvent tick callback cleanup lane owns one.
   */
  void DestroyHeapLuaObjectCleanupLane(
    LuaPlus::LuaObject*& cleanupLaneObject
  )
  {
    LuaPlus::LuaObject* const object = cleanupLaneObject;
    if (!object) {
      return;
    }

    object->~LuaObject();
    operator delete(object);
  }

  void ClearUnitRequestedRates(
    moho::Unit* unit
  )
  {
    unit->mUnitVarDat.mMaintainenceCost.ENERGY = 0.0f;
    unit->mUnitVarDat.mMaintainenceCost.MASS = 0.0f;
  }

} // namespace

/**
 * Materializes one temporary `RRef_CEconRequest` and copies `(mObj,mType)`
 * lanes into caller-owned output storage.
 */
namespace gpg
{
} // namespace gpg

namespace moho
{
  gpg::RType* SEconValue::sType = nullptr;
  gpg::RType* CEconRequest::sType = nullptr;
  gpg::RType* CEconomyEvent::sType = nullptr;
  gpg::RType* CEconomyEvent::sPointerType = nullptr;
  CScrLuaMetatableFactory<CEconomyEvent> CScrLuaMetatableFactory<CEconomyEvent>::sInstance{};

  namespace
  {
    gpg::RType* PreregisterCEconomyEventPointerType()
    {
      static gpg::RPointerType<moho::CEconomyEvent> sDescriptor;
      gpg::PreRegisterRType(typeid(moho::CEconomyEvent*), &sDescriptor);
      return &sDescriptor;
    }
  } // namespace

  /**
   * On first call, pre-registers the static `RPointerType<CEconomyEvent>` descriptor. After that, lazily caches the
   * `LookupRType(typeid(CEconomyEvent*))` result in `sPointerType` and returns it.
   */
  gpg::RType* CEconomyEvent::GetPointerType()
  {
    static const bool sOnceInit = (PreregisterCEconomyEventPointerType(), true);
    (void)sOnceInit;

    if (!sPointerType) {
      sPointerType = gpg::LookupRType(typeid(CEconomyEvent*));
    }
    return sPointerType;
  }

  /**
   * Constructs/preregisters RTTI metadata for `moho::CEconomyEvent`.
   */
  [[nodiscard]] gpg::RType* preregister_CEconomyEventTypeInfo()
  {
    static CEconomyEventTypeInfo typeInfo;
    gpg::PreRegisterRType(typeid(CEconomyEvent), &typeInfo);
    return &typeInfo;
  }

  /**
   * Initializes one economy-request node with requested-per-second values,
   * clears granted lanes, and links into the economy consumption list head.
   */
  CEconRequest::CEconRequest(
    const SEconValue& perSecond,
    CEconomy* const economy
  )
    : mNode()
    , mRequested(perSecond)
    , mGranted{}
  {
    mNode.ListLinkBefore(&economy->mConsumptionData);
  }

  /**
   * Allocates one `CEconRequest`, resets intrusive links/economy values, and
   * publishes the object as an unowned construct result.
   */
  void CEconRequest::MemberConstruct(
    gpg::ReadArchive&,
    const int,
    const gpg::RRef&,
    gpg::SerConstructResult& result
  )
  {
    result.SetUnowned(gpg::MakeRRef(new CEconRequest()), 0u);
  }

  /**
   * Deserializes requested and granted economy-value lanes.
   */
  void CEconRequest::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    if (archive == nullptr) {
      return;
    }

    const gpg::RRef nullOwner{};
    gpg::RType* const econValueType = gpg::RTypeOf<moho::SEconValue>();
    GPG_ASSERT(econValueType != nullptr);

    archive->Read(econValueType, &mRequested, nullOwner);
    archive->Read(econValueType, &mGranted, nullOwner);
  }

  /**
   * Serializes requested and granted economy-value lanes.
   */
  void CEconRequest::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    if (archive == nullptr) {
      return;
    }

    const gpg::RRef nullOwner{};
    gpg::RType* const econValueType = gpg::RTypeOf<moho::SEconValue>();
    GPG_ASSERT(econValueType != nullptr);

    archive->Write(econValueType, &mRequested, nullOwner);
    archive->Write(econValueType, &mGranted, nullOwner);
  }

  /**
   * Computes limiting fulfillment ratio for requested economy lanes by
   * selecting the smallest granted/requested ratio across energy and mass.
   */
  float CEconRequest::LimitingRate() const
  {
    float limitingRate = 1.0f;

    if (mRequested.energy > 0.0f) {
      const float energyRatio = mGranted.energy / mRequested.energy;
      if (energyRatio <= limitingRate) {
        limitingRate = energyRatio;
      }
    }

    if (mRequested.mass > 0.0f) {
      const float massRatio = mGranted.mass / mRequested.mass;
      if (massRatio <= limitingRate) {
        limitingRate = massRatio;
      }
    }

    return limitingRate;
  }
} // namespace moho

moho::CEconomyEvent::CEconomyEvent(
  Unit* const unit,
  const float requestedEnergy,
  const float requestedMass,
  const float durationSeconds,
  const LuaPlus::LuaObject& progressCallback
)
  : CScriptEvent()
  , mUnit(unit)
  , mRequestedPerTick{}
  , mRequest(nullptr)
  , mProgressCallback(progressCallback)
  , mRemainingTicks(static_cast<std::int32_t>(durationSeconds * 10.0f))
  , mTotalTicks(mRemainingTicks)
{
  auto* const entity = static_cast<Entity*>(mUnit);
  auto* const sim = entity->SimulationRef;
  LuaPlus::LuaState* const luaState = sim ? sim->GetLuaState() : nullptr;

  LuaPlus::LuaObject metatable = GetEconomyEventFactory(luaState);
  LuaPlus::LuaObject arg1;
  LuaPlus::LuaObject arg2;
  LuaPlus::LuaObject arg3;
  CreateLuaObject(metatable, arg1, arg2, arg3);

  const std::int32_t clampedRemaining = mRemainingTicks > 1 ? mRemainingTicks : 1;
  mRemainingTicks = clampedRemaining;

  const float scale = 1.0f / static_cast<float>(clampedRemaining);
  mRequestedPerTick.energy = requestedEnergy * scale;
  mRequestedPerTick.mass = requestedMass * scale;

  auto* const army = entity->ArmyRef;
  CEconomy* const economyInfo = army->GetEconomy();

  mRequest = new CEconRequest{};
  mRequest->mRequested = mRequestedPerTick;
  mRequest->mGranted.energy = 0.0f;
  mRequest->mGranted.mass = 0.0f;
  IntrusiveLinkBefore(mRequest->mNode, economyInfo->mConsumptionData);
}

moho::CEconomyEvent::CEconomyEvent()
  : CScriptEvent()
  , mUnit(nullptr)
  , mRequestedPerTick{}
  , mRequest(nullptr)
  , mProgressCallback()
  , mRemainingTicks(0)
  , mTotalTicks(0)
{}

moho::CEconomyEvent::~CEconomyEvent()
{
  ClearUnitRequestedRates(mUnit);
  mProgressCallback = LuaPlus::LuaObject{};
  DestroyEconomyRequestPointer(mRequest);
}

gpg::RType* moho::CEconomyEvent::GetClass() const
{
  return gpg::CachedLookup<moho::CEconomyEvent>(moho::CEconomyEvent::sType);
}

gpg::RRef moho::CEconomyEvent::GetDerivedObjectRef()
{
  return gpg::MakeTypedRef(this, gpg::CachedLookup<moho::CEconomyEvent>(moho::CEconomyEvent::sType));
}

void moho::CEconomyEvent::ProcessTick()
{
  if (mRemainingTicks != 0 && mRequest != nullptr && mUnit != nullptr) {
    mUnit->mUnitVarDat.mMaintainenceCost.ENERGY = mRequestedPerTick.energy;
    mUnit->mUnitVarDat.mMaintainenceCost.MASS = mRequestedPerTick.mass;

    if (mRequest->mGranted.energy >= mRequestedPerTick.energy && mRequest->mGranted.mass >= mRequestedPerTick.mass) {
      LuaPlus::LuaObject* callbackUnitLuaCleanupLane = nullptr;
      const SEconValue granted = TakeGrantedResourcesAndReset(mRequest);
      mUnit->mUnitVarDat.mResourcesSpent.ENERGY += granted.energy;
      mUnit->mUnitVarDat.mResourcesSpent.MASS += granted.mass;
      mUnit->NoteBeatAccumulated(); // Added in our engine implementation, sim_UnitFlagLists

      --mRemainingTicks;

      if (!mProgressCallback.IsNil()) {
        // A failing progress script is logged, not propagated.
        const LuaPlus::LuaFunction<void> progressCallback(mProgressCallback);
        try {
          const float progress = 1.0f - static_cast<float>(mRemainingTicks) / static_cast<float>(mTotalTicks);
          progressCallback.Call_ObjectNum(mUnit->GetLuaObject(), progress);
        } catch (const fa::runtime_error& error) {
          gpg::Warnf("Error executing progress function: %s", error.what());
        }
      }

      if (mRemainingTicks == 0) {
        DestroyEconomyRequestPointer(mRequest);
        EventSetSignaled(true);
      }

      DestroyHeapLuaObjectCleanupLane(callbackUnitLuaCleanupLane);
    }
  } else {
    ClearUnitRequestedRates(mUnit);
  }
}

bool moho::CEconomyEvent::IsDone() const noexcept
{
  return mRemainingTicks == 0;
}

moho::CScrLuaMetatableFactory<moho::CEconomyEvent>::CScrLuaMetatableFactory()
  : CScrLuaObjectFactory(CScrLuaObjectFactory::AllocateFactoryObjectIndex())
{}

moho::CScrLuaMetatableFactory<moho::CEconomyEvent>& moho::CScrLuaMetatableFactory<moho::CEconomyEvent>::Instance()
{
  return sInstance;
}

LuaPlus::LuaObject moho::CScrLuaMetatableFactory<moho::CEconomyEvent>::Create(
  LuaPlus::LuaState* const state
)
{
  return SCR_CreateSimpleMetatable(state);
}

namespace
{
} // namespace

moho::CEconomyEventTypeInfo::~CEconomyEventTypeInfo() = default;

const char* moho::CEconomyEventTypeInfo::GetName() const
{
  return "CEconomyEvent";
}

void moho::CEconomyEventTypeInfo::Init()
{
  size_ = sizeof(CEconomyEvent);
  AddCScriptEventBaseToCEconomyEventType(this);
  gpg::RType::Init();
  Finish();
}

int moho::cfunc_CreateEconomyEvent(
  lua_State* const luaContext
)
{
  auto* const state = ResolveBindingState(luaContext);
  return cfunc_CreateEconomyEventL(state);
}

/**
 * Publishes the global Lua binder definition for `CreateEconomyEvent`.
 */
moho::CScrLuaInitForm* moho::func_CreateEconomyEvent_LuaFuncDef()
{
  static CScrLuaBinder binder(
    moho::SCR_SimLuaInitSet(),
    "CreateEconomyEvent",
    &moho::cfunc_CreateEconomyEvent,
    nullptr,
    "<global>",
    kCreateEconomyEventLuaHelp
  );
  return &binder;
}

int moho::cfunc_CreateEconomyEventL(
  LuaPlus::LuaState* const state
)
{
  const int argCount = lua_gettop(state->m_state);
  if (argCount < 4 || argCount > 5) {
    RaiseLuaArgCountError(state, kCreateEconomyEventHelp, 4, 5, argCount);
  }

  lua_settop(state->m_state, 5);

  const LuaPlus::LuaObject unitObject(LuaPlus::LuaStackObject(state, 1));
  Unit* const unit = ResolveUnitFromLuaObject(unitObject, state);

  const float energy = ReadLuaNumberOrError(state, 2);
  const float mass = ReadLuaNumberOrError(state, 3);
  const float duration = ReadLuaNumberOrError(state, 4);

  const LuaPlus::LuaObject callbackObject(LuaPlus::LuaStackObject(state, 5));
  auto* const event = new CEconomyEvent(unit, energy, mass, duration, callbackObject);
  unit->mEconomyEventListHead.push_back(event);
#if SCFA_ARCH_64BIT
  unit->NoteEconomyEvent(); // sim_EconomyEventHint
#endif

  event->mLuaObj.PushStack(state);
  return 1;
}

int moho::cfunc_RemoveEconomyEvent(
  lua_State* const luaContext
)
{
  auto* const state = ResolveBindingState(luaContext);
  return cfunc_RemoveEconomyEventL(state);
}

/**
 * Publishes the global Lua binder definition for `RemoveEconomyEvent`.
 */
moho::CScrLuaInitForm* moho::func_RemoveEconomyEvent_LuaFuncDef()
{
  static CScrLuaBinder binder(
    moho::SCR_SimLuaInitSet(),
    "RemoveEconomyEvent",
    &moho::cfunc_RemoveEconomyEvent,
    nullptr,
    "<global>",
    kRemoveEconomyEventLuaHelp
  );
  return &binder;
}

int moho::cfunc_RemoveEconomyEventL(
  LuaPlus::LuaState* const state
)
{
  const int argCount = lua_gettop(state->m_state);
  if (argCount != 2) {
    RaiseLuaArgCountError(state, kRemoveEconomyEventHelp, 2, argCount);
  }

  const LuaPlus::LuaObject payload(LuaPlus::LuaStackObject(state, 2));
  CEconomyEvent* const event = func_GetCEconomyEvent(payload, state);
  delete event;
  return 0;
}

int moho::cfunc_EconomyEventIsDone(
  lua_State* const luaContext
)
{
  auto* const state = ResolveBindingState(luaContext);
  return cfunc_EconomyEventIsDoneL(state);
}

/**
 * Publishes the global Lua binder definition for `EconomyEventIsDone`.
 */
moho::CScrLuaInitForm* moho::func_EconomyEventIsDone_LuaFuncDef()
{
  static CScrLuaBinder binder(
    moho::SCR_SimLuaInitSet(),
    "EconomyEventIsDone",
    &moho::cfunc_EconomyEventIsDone,
    nullptr,
    "<global>",
    kEconomyEventIsDoneLuaHelp
  );
  return &binder;
}

int moho::cfunc_EconomyEventIsDoneL(
  LuaPlus::LuaState* const state
)
{
  const int argCount = lua_gettop(state->m_state);
  if (argCount != 1) {
    RaiseLuaArgCountError(state, kEconomyEventIsDoneHelp, 1, argCount);
  }

  const LuaPlus::LuaObject payload(LuaPlus::LuaStackObject(state, 1));
  const CEconomyEvent* const event = func_GetCEconomyEvent(payload, state);
  lua_pushboolean(state->m_state, event->mRemainingTicks == 0);
  return 1;
}

moho::CEconomyEvent* moho::func_GetCEconomyEvent(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  return ResolveTypedGameObject<CEconomyEvent>(
    object, state, gpg::CachedLookup<moho::CEconomyEvent>(moho::CEconomyEvent::sType)
  );
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  PreregisterCEconomyEventPointerType_bf228f,
  moho::PreregisterCEconomyEventPointerType
)
GPG_PREREGISTER_INIT(
  preregister_CEconomyEventTypeInfo_bf228f,
  moho::preregister_CEconomyEventTypeInfo
)

namespace
{
  /**
   * Drives this file's Lua binder definitions.
   *
   * Each `func_*_LuaFuncDef` builds a function-local `CScrLuaBinder` and links
   * it into its init-form set.
   *
   * This object is that call, and the source-level invocation that keeps these
   * definitions off the linker's dead-strip list.
   */
  struct CEconomyEventLuaFuncDefBootstrap
  {
    CEconomyEventLuaFuncDefBootstrap()
    {
      (void)::moho::func_CreateEconomyEvent_LuaFuncDef();
      (void)::moho::func_RemoveEconomyEvent_LuaFuncDef();
      (void)::moho::func_EconomyEventIsDone_LuaFuncDef();
    }
  };

  const CEconomyEventLuaFuncDefBootstrap gCEconomyEventLuaFuncDefBootstrap{};

  moho::CScrLuaClassBinder gEconomyEventClassBinder(
    moho::SCR_SimLuaInitSet(),
    "moho.EconomyEvent",
    &moho::CScrLuaMetatableFactory<moho::CEconomyEvent>::Instance(),
    "CEconomyEvent",
    ""
  );
} // namespace

namespace moho
{
  void CEconomyEvent::MemberConstruct(
    gpg::ReadArchive&,
    const int,
    const gpg::RRef&,
    gpg::SerConstructResult& result
  )
  {
    result.SetUnowned(gpg::MakeRRef(new CEconomyEvent()), 0u);
  }

  void CEconomyEvent::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    const gpg::RRef owner{};
    archive->Read(gpg::RTypeOf<CScriptEvent>(), static_cast<CScriptEvent*>(this), owner);
    archive->ReadPointer(&mUnit, &owner);
    archive->Read(gpg::RTypeOf<SEconValue>(), &mRequestedPerTick, owner);

    CEconRequest* request = nullptr;
    archive->ReadPointerOwned(&request, &owner);
    CEconRequest* const replaced = mRequest;
    mRequest = request;
    delete replaced;

    archive->Read(gpg::RTypeOf<LuaPlus::LuaObject>(), &mProgressCallback, owner);
    archive->ReadInt(&mRemainingTicks);
    archive->ReadInt(&mTotalTicks);
  }

  void CEconomyEvent::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    const gpg::RRef owner{};
    archive->Write(gpg::RTypeOf<CScriptEvent>(), static_cast<const CScriptEvent*>(this), owner);
    archive->WritePointer(mUnit, gpg::TrackedPointerState::Unowned, owner);
    archive->Write(gpg::RTypeOf<SEconValue>(), &mRequestedPerTick, owner);
    archive->WritePointer(mRequest, gpg::TrackedPointerState::Owned, owner);
    archive->Write(gpg::RTypeOf<LuaPlus::LuaObject>(), &mProgressCallback, owner);
    archive->WriteInt(mRemainingTicks);
    archive->WriteInt(mTotalTicks);
  }

  struct CEconRequestConstruct : gpg::SerConstructHelper<CEconRequest>
  {};

  struct CEconRequestSerializer : gpg::SerSaveLoadHelper<CEconRequest>
  {};

  struct CEconomyEventConstruct : gpg::SerConstructHelper<CEconomyEvent>
  {};

  struct CEconomyEventSerializer : gpg::SerSaveLoadHelper<CEconomyEvent>
  {};
} // namespace moho

namespace
{
  moho::CEconRequestConstruct gCEconRequestConstruct;

  moho::CEconRequestSerializer gCEconRequestSerializer;

  moho::CEconomyEventConstruct gCEconomyEventConstruct;

  moho::CEconomyEventSerializer gCEconomyEventSerializer;
} // namespace
