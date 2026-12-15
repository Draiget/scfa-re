// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/lua/ScrLuaUserData.h"
#include "CScriptEvent.h"

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <new>
#include <string>
#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "moho/ai/CAimManipulator.h"
#include "moho/ai/CAiAttackerImpl.h"
#include "moho/ai/CAiBrain.h"
#include "moho/ai/CAiNavigatorImpl.h"
#include "moho/ai/CAiPersonality.h"
#include "moho/animation/CAniActor.h"
#include "moho/ai/CBuilderArmManipulator.h"
#include "moho/animation/CSlaveManipulator.h"
#include "moho/animation/CThrustManipulator.h"
#include "moho/animation/CSlideManipulator.h"
#include "moho/animation/CAnimationManipulator.h"
#include "moho/animation/IAniManipulator.h"
#include "moho/audio/HSound.h"
#include "moho/collision/CCollisionManipulator.h"
#include "moho/debug/CPathDebugger.h"
#include "moho/effects/rendering/IEffect.h"
#include "moho/entity/Entity.h"
#include "moho/entity/MotorFallDown.h"
#include "moho/entity/Prop.h"
#include "moho/entity/UserEntity.h"
#include "moho/projectile/Projectile.h"
#include "moho/render/CDecalHandle.h"
#include "moho/render/camera/CameraImpl.h"
#include "moho/misc/StatItem.h"
#include "moho/lua/CScrLuaObjectFactory.h"
#include "moho/script/CUnitScriptTask.h"
#include "moho/script/ScriptedDecal.h"
#include "moho/sim/ReconBlip.h"
#include "moho/sim/CPlatoon.h"
#include "moho/unit/CUnitCommand.h"
#include "moho/unit/core/Unit.h"
#include "moho/unit/core/UnitWeapon.h"
#include "moho/unit/core/UserUnit.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "gpg/core/reflection/Reflection.h"

using namespace moho;

namespace
{

  /**
   * Materializes the startup `CScriptEventTypeInfo` object and pre-registers
   * reflected metadata for `typeid(CScriptEvent)`.
   */
  [[nodiscard]] gpg::RType* PreRegisterCScriptEventTypeInfo()
  {
    static moho::CScriptEventTypeInfo sInstance;
    gpg::PreRegisterRType(typeid(CScriptEvent), &sInstance);
    return &sInstance;
  }

  gpg::RType* CachedCBoneEntityManipulatorType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CBoneEntityManipulator");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CBoneEntityManipulator");
    }
    return cached;
  }

  gpg::RType* CachedCBuilderArmManipulatorType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CBuilderArmManipulator");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CBuilderArmManipulator");
    }
    return cached;
  }

  gpg::RType* CachedCSlaveManipulatorType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CSlaveManipulator");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CSlaveManipulator");
    }
    return cached;
  }

  gpg::RType* CachedCThrustManipulatorType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CThrustManipulator");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CThrustManipulator");
    }
    return cached;
  }

  gpg::RType* CachedCSlideManipulatorType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CSlideManipulator");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CSlideManipulator");
    }
    return cached;
  }

  gpg::RType* CachedCUnitCommandType()
  {
    return CUnitCommand::StaticGetClass();
  }

  gpg::RType* CachedCDamageType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CDamage");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CDamage");
    }
    return cached;
  }

  gpg::RType* CachedCMauiBorderType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CMauiBorder");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CMauiBorder");
    }
    return cached;
  }

  gpg::RType* CachedCMauiMeshType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CMauiMesh");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CMauiMesh");
    }
    return cached;
  }

  gpg::RType* CachedCDiscoveryServiceType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CDiscoveryService");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CDiscoveryService");
    }
    return cached;
  }

  gpg::RType* CachedCollisionBeamEntityType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CollisionBeamEntity");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CollisionBeamEntity");
    }
    return cached;
  }

  gpg::RType* CachedCMatchLobbyType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CLobby");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CLobby");
    }
    return cached;
  }

  gpg::RType* CachedCUIWorldViewType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CUIWorldView");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CUIWorldView");
    }
    return cached;
  }

  gpg::RType* CachedCUIWorldMeshType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CUIWorldMesh");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CUIWorldMesh");
    }
    return cached;
  }

  gpg::RType* CachedCMauiHistogramType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CMauiHistogram");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CMauiHistogram");
    }
    return cached;
  }

  gpg::RType* CachedCUIMapPreviewType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CUIMapPreview");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CUIMapPreview");
    }
    return cached;
  }

  gpg::RType* CachedCMauiCursorType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CMauiCursor");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CMauiCursor");
    }
    return cached;
  }

  gpg::RType* CachedCMauiItemListType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CMauiItemList");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CMauiItemList");
    }
    return cached;
  }

  gpg::RType* CachedCMauiMovieType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CMauiMovie");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CMauiMovie");
    }
    return cached;
  }

  gpg::RType* CachedCMauiScrollbarType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CMauiScrollbar");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CMauiScrollbar");
    }
    return cached;
  }

  gpg::RType* CachedCMauiTextType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CMauiText");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CMauiText");
    }
    return cached;
  }

  gpg::RType* CachedCMauiControlType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CMauiControl");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CMauiControl");
    }
    return cached;
  }

  gpg::RType* CachedCMauiEditType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CMauiEdit");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CMauiEdit");
    }
    return cached;
  }

  gpg::RType* CachedCMauiBitmapType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CMauiBitmap");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CMauiBitmap");
    }
    return cached;
  }

  gpg::RType* CachedCMauiFrameType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CMauiFrame");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CMauiFrame");
    }
    return cached;
  }

  gpg::RType* CachedCMauiLuaDraggerType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("CMauiLuaDragger");
    }
    if (!cached) {
      cached = gpg::REF_FindTypeNamed("Moho::CMauiLuaDragger");
    }
    return cached;
  }

  constexpr const char* kExpectedGameObjectError = "Expected a game object. (Did you call with '.' instead of ':'?)";
  constexpr const char* kDestroyedGameObjectError = "Game object has been destroyed";
  constexpr const char* kIncorrectGameObjectTypeError =
    "Incorrect type of game object.  (Did you call with '.' instead of ':'?)";

  [[nodiscard]]
  gpg::RRef CreateScriptEventRefOwned()
  {
    gpg::RRef out{};
    auto* const event = static_cast<CScriptEvent*>(::operator new(sizeof(CScriptEvent)));
    new (event) CScriptEvent();
    out = gpg::MakeRRef<moho::CScriptEvent>(event);
    return out;
  }

  void DeleteScriptEventOwned(
    void* object
  )
  {
    delete static_cast<CScriptEvent*>(object);
  }

  [[nodiscard]]
  gpg::RRef ConstructScriptEventRefInPlace(
    void* objectStorage
  )
  {
    auto* const event = static_cast<CScriptEvent*>(objectStorage);
    if (event) {
      new (event) CScriptEvent();
    }
    gpg::RRef out{};
    out = gpg::MakeRRef<moho::CScriptEvent>(event);
    return out;
  }

  void DestroyScriptEventInPlace(
    void* object
  )
  {
    auto* const event = static_cast<CScriptEvent*>(object);
    if (event) {
      event->~CScriptEvent();
    }
  }

  /**
   * Assigns `newRefFunc_` and `ctorRefFunc_` callback lanes on one RType.
   */
  gpg::RType* ConfigureScriptEventRefCreateCallbacks(
    gpg::RType* const typeInfo
  )
  {
    typeInfo->newRefFunc_ = &CreateScriptEventRefOwned;
    typeInfo->ctorRefFunc_ = &ConstructScriptEventRefInPlace;
    return typeInfo;
  }

  /**
   * Assigns `deleteFunc_` and `dtrFunc_` callback lanes on one RType.
   */
  gpg::RType* ConfigureScriptEventRefDestroyCallbacks(
    gpg::RType* const typeInfo
  )
  {
    typeInfo->deleteFunc_ = &DeleteScriptEventOwned;
    typeInfo->dtrFunc_ = &DestroyScriptEventInPlace;
    return typeInfo;
  }

  /**
   * Assigns all reflection object-lifecycle callback lanes on one RType.
   */
  gpg::RType* ConfigureScriptEventRefCallbacks(
    gpg::RType* const typeInfo
  )
  {
    (void)ConfigureScriptEventRefCreateCallbacks(typeInfo);
    (void)ConfigureScriptEventRefDestroyCallbacks(typeInfo);
    return typeInfo;
  }

} // namespace

namespace moho
{
  gpg::RType* CScriptEvent::sType = nullptr;
}

CScriptEvent::CScriptEvent() {}

CScriptEvent::CScriptEvent(
  const LuaPlus::LuaObject& scriptFactory
)
  : CTaskEvent()
  , CScriptObject(scriptFactory, LuaPlus::LuaObject{}, LuaPlus::LuaObject{}, LuaPlus::LuaObject{})
{}

CScriptEvent::~CScriptEvent() {}

gpg::RType* CScriptEvent::GetClass() const
{
  return gpg::RTypeOf<CScriptEvent>();
}

/**
 * Lazily resolves the distinct event descriptor rather than its script-object base.
 */
gpg::RType* CScriptEvent::StaticGetClass()
{
  return gpg::RTypeOf<CScriptEvent>();
}

gpg::RRef CScriptEvent::GetDerivedObjectRef()
{
  gpg::RRef out{};
  out = gpg::MakeRRef<moho::CScriptEvent>(this);
  return out;
}

void CScriptEvent::MemberDeserialize(
  gpg::ReadArchive* const archive
)
{
  gpg::RRef ownerRef{};

  gpg::RType* const taskEventType = gpg::RTypeOf<CTaskEvent>();
  archive->Read(taskEventType, static_cast<CTaskEvent*>(this), ownerRef);

  gpg::RType* scriptObjectType = CScriptObject::sType;
  if (!scriptObjectType) {
    scriptObjectType = gpg::LookupRType(typeid(CScriptObject));
    CScriptObject::sType = scriptObjectType;
  }
  archive->Read(scriptObjectType, static_cast<CScriptObject*>(this), ownerRef);
}

void CScriptEvent::MemberSerialize(
  gpg::WriteArchive* const archive
) const
{
  gpg::RRef ownerRef{};

  gpg::RType* const taskEventType = gpg::RTypeOf<CTaskEvent>();
  archive->Write(taskEventType, static_cast<const CTaskEvent*>(this), ownerRef);

  gpg::RType* scriptObjectType = CScriptObject::sType;
  if (!scriptObjectType) {
    scriptObjectType = gpg::LookupRType(typeid(CScriptObject));
    CScriptObject::sType = scriptObjectType;
  }
  archive->Write(scriptObjectType, static_cast<const CScriptObject*>(this), ownerRef);
}

CScriptObject* moho::SCR_GetScriptObjectFromLuaObject(
  const LuaPlus::LuaObject& object
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    return nullptr;
  }

  return *scriptObjectSlot;
}

CScriptObject** moho::SCR_FromLua_CScriptObject(
  const LuaPlus::LuaObject& object
)
{
  return moho::SCR_ScriptObjectSlot(object);
}

/**
 * Converts one Lua `_c_object` payload to `CScriptEvent*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CScriptEvent* moho::SCR_FromLua_CScriptEvent(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<CScriptEvent>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CScriptEvent*>(upcast.mObj);
}

Unit* moho::SCR_FromLua_Unit(
  const LuaPlus::LuaObject& object
)
{
  LuaPlus::LuaState* const activeState = object.GetActiveState();
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(activeState ? activeState->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(activeState ? activeState->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<Unit>());
  if (!upcast.mObj) {
    luaL_error(activeState ? activeState->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<Unit*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CUnitScriptTask*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CUnitScriptTask* moho::SCR_FromLua_CUnitScriptTask(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<CUnitScriptTask>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CUnitScriptTask*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `UnitWeapon*` and raises Lua errors
 * for missing, destroyed, or type-mismatched game objects.
 */
UnitWeapon* moho::SCR_FromLua_UnitWeapon(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<UnitWeapon>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  {
#if SCFA_ARCH_64BIT
    // Added in our engine implementation (sim_PoseSleep): a script call on a weapon may change what its
    // aim manipulator does.
    if (auto* const weapon = static_cast<UnitWeapon*>(upcast.mObj); weapon != nullptr && weapon->mUnit != nullptr) {
      POSE_WakeActor(weapon->mUnit->AniActor);
    }
#endif
    return static_cast<UnitWeapon*>(upcast.mObj);
  }
}

/**
 * Converts one Lua `_c_object` payload to `UnitWeapon*`; raises Lua errors for missing payload or wrong runtime type,
 * and returns nullptr for destroyed game objects.
 */
UnitWeapon* moho::SCR_FromLua_UnitWeaponOpt(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<UnitWeapon>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<UnitWeapon*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CAimManipulator*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CAimManipulator* moho::SCR_FromLua_CAimManipulator(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<CAimManipulator>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  {
#if SCFA_ARCH_64BIT
    // Added in our engine implementation (sim_PoseSleep): a script call on a manipulator may change what
    // its pose step does.
    if (auto* const manipulator = static_cast<CAimManipulator*>(upcast.mObj); manipulator != nullptr) {
      POSE_WakeActor(static_cast<IAniManipulator*>(manipulator)->mOwnerActor);
    }
#endif
    return static_cast<CAimManipulator*>(upcast.mObj);
  }
}

/**
 * Converts one Lua `_c_object` payload to `CBoneEntityManipulator*` and raises
 * Lua errors for missing, destroyed, or type-mismatched game objects.
 */
CBoneEntityManipulator* moho::SCR_FromLua_CBoneEntityManipulator(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const manipulatorType = CachedCBoneEntityManipulatorType();
  const gpg::RRef upcast = manipulatorType ? gpg::REF_UpcastPtr(sourceRef, manipulatorType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  {
#if SCFA_ARCH_64BIT
    // Added in our engine implementation (sim_PoseSleep): a script call on a manipulator may change what
    // its pose step does.
    if (auto* const manipulator = static_cast<CBoneEntityManipulator*>(upcast.mObj); manipulator != nullptr) {
      POSE_WakeActor(static_cast<IAniManipulator*>(manipulator)->mOwnerActor);
    }
#endif
    return static_cast<CBoneEntityManipulator*>(upcast.mObj);
  }
}

/**
 * Converts one Lua `_c_object` payload to `CBuilderArmManipulator*` and
 * raises Lua errors for missing, destroyed, or type-mismatched game objects.
 */
CBuilderArmManipulator* moho::SCR_FromLua_CBuilderArmManipulator(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const builderArmType = CachedCBuilderArmManipulatorType();
  const gpg::RRef upcast = builderArmType ? gpg::REF_UpcastPtr(sourceRef, builderArmType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  {
#if SCFA_ARCH_64BIT
    // Added in our engine implementation (sim_PoseSleep): a script call on a manipulator may change what
    // its pose step does.
    if (auto* const manipulator = static_cast<CBuilderArmManipulator*>(upcast.mObj); manipulator != nullptr) {
      POSE_WakeActor(static_cast<IAniManipulator*>(manipulator)->mOwnerActor);
    }
#endif
    return static_cast<CBuilderArmManipulator*>(upcast.mObj);
  }
}

/**
 * Converts one Lua `_c_object` payload to `CCollisionManipulator*` and raises
 * Lua errors for missing, destroyed, or type-mismatched game objects.
 */
CCollisionManipulator* moho::SCR_FromLua_CCollisionManipulator(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<CCollisionManipulator>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  {
#if SCFA_ARCH_64BIT
    // Added in our engine implementation (sim_PoseSleep): a script call on a manipulator may change what
    // its pose step does.
    if (auto* const manipulator = static_cast<CCollisionManipulator*>(upcast.mObj); manipulator != nullptr) {
      POSE_WakeActor(static_cast<IAniManipulator*>(manipulator)->mOwnerActor);
    }
#endif
    return static_cast<CCollisionManipulator*>(upcast.mObj);
  }
}

/**
 * Converts one Lua `_c_object` payload to `IAniManipulator*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
IAniManipulator* moho::SCR_FromLua_IAniManipulator(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<IAniManipulator>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  {
#if SCFA_ARCH_64BIT
    // Added in our engine implementation (sim_PoseSleep): a script call on a manipulator may change what
    // its pose step does.
    if (auto* const manipulator = static_cast<IAniManipulator*>(upcast.mObj); manipulator != nullptr) {
      POSE_WakeActor(static_cast<IAniManipulator*>(manipulator)->mOwnerActor);
    }
#endif
    return static_cast<IAniManipulator*>(upcast.mObj);
  }
}

/**
 * Converts one Lua `_c_object` payload to `IAniManipulator*`; raises Lua errors for missing payload or wrong runtime
 * type, and returns nullptr for destroyed game objects.
 */
IAniManipulator* moho::SCR_FromLua_IAniManipulatorOpt(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<IAniManipulator>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  {
#if SCFA_ARCH_64BIT
    // Added in our engine implementation (sim_PoseSleep): a script call on a manipulator may change what
    // its pose step does.
    if (auto* const manipulator = static_cast<IAniManipulator*>(upcast.mObj); manipulator != nullptr) {
      POSE_WakeActor(static_cast<IAniManipulator*>(manipulator)->mOwnerActor);
    }
#endif
    return static_cast<IAniManipulator*>(upcast.mObj);
  }
}

/**
 * Converts one Lua `_c_object` payload to `IEffect*` and raises Lua errors
 * for missing, destroyed, or type-mismatched game objects.
 */
IEffect* moho::SCR_FromLua_IEffect(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, moho::IEffect::StaticGetClass());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<IEffect*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `IEffect*`; raises Lua errors for missing payload or wrong runtime type, and
 * returns nullptr for destroyed game objects.
 */
IEffect* moho::SCR_FromLua_IEffectOpt(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, moho::IEffect::StaticGetClass());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<IEffect*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CDecalHandle*`; raises Lua errors for missing payload or wrong runtime type,
 * and returns nullptr for destroyed game objects.
 */
CDecalHandle* moho::SCR_FromLua_CDecalHandleOpt(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<CDecalHandle>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CDecalHandle*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CAnimationManipulator*` and raises
 * Lua errors for missing, destroyed, or type-mismatched game objects.
 */
CAnimationManipulator* moho::SCR_FromLua_CAnimationManipulator(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast =
    gpg::REF_UpcastPtr(sourceRef, gpg::CachedLookup<CAnimationManipulator>(CAnimationManipulator::sType));
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  {
#if SCFA_ARCH_64BIT
    // Added in our engine implementation (sim_PoseSleep): a script call on a manipulator may change what
    // its pose step does.
    if (auto* const manipulator = static_cast<CAnimationManipulator*>(upcast.mObj); manipulator != nullptr) {
      POSE_WakeActor(static_cast<IAniManipulator*>(manipulator)->mOwnerActor);
    }
#endif
    return static_cast<CAnimationManipulator*>(upcast.mObj);
  }
}

/**
 * Converts one Lua `_c_object` payload to `CSlaveManipulator*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CSlaveManipulator* moho::SCR_FromLua_CSlaveManipulator(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const manipulatorType = CachedCSlaveManipulatorType();
  const gpg::RRef upcast = manipulatorType ? gpg::REF_UpcastPtr(sourceRef, manipulatorType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  {
#if SCFA_ARCH_64BIT
    // Added in our engine implementation (sim_PoseSleep): a script call on a manipulator may change what
    // its pose step does.
    if (auto* const manipulator = static_cast<CSlaveManipulator*>(upcast.mObj); manipulator != nullptr) {
      POSE_WakeActor(static_cast<IAniManipulator*>(manipulator)->mOwnerActor);
    }
#endif
    return static_cast<CSlaveManipulator*>(upcast.mObj);
  }
}

/**
 * Converts one Lua `_c_object` payload to `CThrustManipulator*` and raises
 * Lua errors for missing, destroyed, or type-mismatched game objects.
 */
CThrustManipulator* moho::SCR_FromLua_CThrustManipulator(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const manipulatorType = CachedCThrustManipulatorType();
  const gpg::RRef upcast = manipulatorType ? gpg::REF_UpcastPtr(sourceRef, manipulatorType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  {
#if SCFA_ARCH_64BIT
    // Added in our engine implementation (sim_PoseSleep): a script call on a manipulator may change what
    // its pose step does.
    if (auto* const manipulator = static_cast<CThrustManipulator*>(upcast.mObj); manipulator != nullptr) {
      POSE_WakeActor(static_cast<IAniManipulator*>(manipulator)->mOwnerActor);
    }
#endif
    return static_cast<CThrustManipulator*>(upcast.mObj);
  }
}

/**
 * Converts one Lua `_c_object` payload to `CSlideManipulator*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CSlideManipulator* moho::SCR_FromLua_CSlideManipulator(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const slideType = CachedCSlideManipulatorType();
  const gpg::RRef upcast = slideType ? gpg::REF_UpcastPtr(sourceRef, slideType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  {
#if SCFA_ARCH_64BIT
    // Added in our engine implementation (sim_PoseSleep): a script call on a manipulator may change what
    // its pose step does.
    if (auto* const manipulator = static_cast<CSlideManipulator*>(upcast.mObj); manipulator != nullptr) {
      POSE_WakeActor(static_cast<IAniManipulator*>(manipulator)->mOwnerActor);
    }
#endif
    return static_cast<CSlideManipulator*>(upcast.mObj);
  }
}

/**
 * Converts one Lua `_c_object` payload to `CollisionBeamEntity*` and raises
 * Lua errors for missing, destroyed, or type-mismatched game objects.
 */
CollisionBeamEntity* moho::SCR_FromLua_CollisionBeamEntity(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const collisionBeamType = CachedCollisionBeamEntityType();
  const gpg::RRef upcast = collisionBeamType ? gpg::REF_UpcastPtr(sourceRef, collisionBeamType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CollisionBeamEntity*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `MotorFallDown*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
MotorFallDown* moho::SCR_FromLua_MotorFallDown(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<MotorFallDown>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<MotorFallDown*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CUnitCommand*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CUnitCommand* moho::SCR_FromLua_CUnitCommand(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, CachedCUnitCommandType());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CUnitCommand*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `HSound*`; raises Lua errors for missing payload or wrong runtime type, and
 * returns nullptr for destroyed game objects.
 */
HSound* moho::SCR_FromLua_HSoundOpt(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<HSound>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<HSound*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `HSound*` and raises Lua errors for
 * missing, destroyed, or type-mismatched game objects.
 */
HSound* moho::SCR_FromLua_HSound(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<HSound>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<HSound*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CDamage*` and raises Lua errors
 * for missing, destroyed, or type-mismatched game objects.
 */
CDamage* moho::SCR_FromLua_CDamage(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const damageType = CachedCDamageType();
  const gpg::RRef upcast = damageType ? gpg::REF_UpcastPtr(sourceRef, damageType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CDamage*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CPathDebugger*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CPathDebugger* moho::SCR_FromLua_CPathDebugger(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<CPathDebugger>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CPathDebugger*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `UserEntity*` and raises Lua errors
 * for missing, destroyed, or type-mismatched game objects.
 */
UserEntity* moho::SCR_FromLua_UserEntity(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<UserEntity>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<UserEntity*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `UserUnit*` and raises Lua errors
 * for missing, destroyed, or type-mismatched game objects.
 */
UserUnit* moho::SCR_FromLua_UserUnit(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<UserUnit>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<UserUnit*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CAiBrain*` and raises Lua errors
 * for missing, destroyed, or type-mismatched game objects.
 */
CAiBrain* moho::SCR_FromLua_CAiBrain(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<CAiBrain>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CAiBrain*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CAiAttackerImpl*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CAiAttackerImpl* moho::SCR_FromLua_CAiAttackerImpl(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<CAiAttackerImpl>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CAiAttackerImpl*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CAiPersonality*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CAiPersonality* moho::SCR_FromLua_CAiPersonality(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<CAiPersonality>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CAiPersonality*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CAiNavigatorImpl*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CAiNavigatorImpl* moho::SCR_FromLua_CAiNavigatorImpl(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<CAiNavigatorImpl>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CAiNavigatorImpl*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CPlatoon*`; raises Lua errors for missing payload or wrong runtime type, and
 * returns nullptr for destroyed game objects.
 */
CPlatoon* moho::SCR_FromLua_CPlatoonOpt(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<CPlatoon>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CPlatoon*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CPlatoon*` and raises Lua errors
 * for missing, destroyed, or type-mismatched game objects.
 */
CPlatoon* moho::SCR_FromLua_CPlatoon(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<CPlatoon>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CPlatoon*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CMauiBorder*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CMauiBorder* moho::SCR_FromLua_CMauiBorder(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const mauiBorderType = CachedCMauiBorderType();
  const gpg::RRef upcast = mauiBorderType ? gpg::REF_UpcastPtr(sourceRef, mauiBorderType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CMauiBorder*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CMauiMesh*` and raises Lua errors
 * for missing, destroyed, or type-mismatched game objects.
 */
CMauiMesh* moho::SCR_FromLua_CMauiMesh(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const mauiMeshType = CachedCMauiMeshType();
  const gpg::RRef upcast = mauiMeshType ? gpg::REF_UpcastPtr(sourceRef, mauiMeshType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CMauiMesh*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CDiscoveryService*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CDiscoveryService* moho::SCR_FromLua_CDiscoveryService(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const discoveryServiceType = CachedCDiscoveryServiceType();
  const gpg::RRef upcast = discoveryServiceType ? gpg::REF_UpcastPtr(sourceRef, discoveryServiceType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CDiscoveryService*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CDiscoveryService*`; raises Lua errors for missing payload or wrong runtime
 * type, and returns nullptr for destroyed game objects.
 */
CDiscoveryService* moho::SCR_FromLua_CDiscoveryServiceOpt(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const discoveryServiceType = CachedCDiscoveryServiceType();
  const gpg::RRef upcast = discoveryServiceType ? gpg::REF_UpcastPtr(sourceRef, discoveryServiceType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CDiscoveryService*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CMatchLobby*`; raises Lua errors for missing payload or wrong runtime type,
 * and returns nullptr for destroyed game objects.
 */
CMatchLobby* moho::SCR_FromLua_CMatchLobbyOpt(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const lobbyType = CachedCMatchLobbyType();
  const gpg::RRef upcast = lobbyType ? gpg::REF_UpcastPtr(sourceRef, lobbyType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CMatchLobby*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CMatchLobby*` and raises Lua errors
 * for missing, destroyed, or type-mismatched game objects.
 */
CMatchLobby* moho::SCR_FromLua_CMatchLobby(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const lobbyType = CachedCMatchLobbyType();
  const gpg::RRef upcast = lobbyType ? gpg::REF_UpcastPtr(sourceRef, lobbyType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CMatchLobby*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CameraImpl*` and raises Lua errors
 * for missing, destroyed, or type-mismatched game objects.
 */
CameraImpl* moho::SCR_FromLua_CameraImpl(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<CameraImpl>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CameraImpl*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CUIWorldView*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CUIWorldView* moho::SCR_FromLua_CUIWorldView(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  LuaPlus::LuaState* activeState = state;
  if (!activeState) {
    activeState = object.GetActiveState();
  }

  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(activeState ? activeState->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(activeState ? activeState->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const worldViewType = CachedCUIWorldViewType();
  const gpg::RRef upcast = worldViewType ? gpg::REF_UpcastPtr(sourceRef, worldViewType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(activeState ? activeState->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CUIWorldView*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CUIWorldMesh*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CUIWorldMesh* moho::SCR_FromLua_CUIWorldMesh(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const worldMeshType = CachedCUIWorldMeshType();
  const gpg::RRef upcast = worldMeshType ? gpg::REF_UpcastPtr(sourceRef, worldMeshType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CUIWorldMesh*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CMauiHistogram*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CMauiHistogram* moho::SCR_FromLua_CMauiHistogram(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const histogramType = CachedCMauiHistogramType();
  const gpg::RRef upcast = histogramType ? gpg::REF_UpcastPtr(sourceRef, histogramType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CMauiHistogram*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CUIMapPreview*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CUIMapPreview* moho::SCR_FromLua_CUIMapPreview(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const mapPreviewType = CachedCUIMapPreviewType();
  const gpg::RRef upcast = mapPreviewType ? gpg::REF_UpcastPtr(sourceRef, mapPreviewType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CUIMapPreview*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CMauiCursor*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CMauiCursor* moho::SCR_FromLua_CMauiCursor(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const mauiCursorType = CachedCMauiCursorType();
  const gpg::RRef upcast = mauiCursorType ? gpg::REF_UpcastPtr(sourceRef, mauiCursorType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CMauiCursor*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CMauiItemList*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CMauiItemList* moho::SCR_FromLua_CMauiItemList(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, CachedCMauiItemListType());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CMauiItemList*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CMauiMovie*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CMauiMovie* moho::SCR_FromLua_CMauiMovie(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const mauiMovieType = CachedCMauiMovieType();
  const gpg::RRef upcast = mauiMovieType ? gpg::REF_UpcastPtr(sourceRef, mauiMovieType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CMauiMovie*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CMauiScrollbar*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CMauiScrollbar* moho::SCR_FromLua_CMauiScrollbar(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const scrollbarType = CachedCMauiScrollbarType();
  const gpg::RRef upcast = scrollbarType ? gpg::REF_UpcastPtr(sourceRef, scrollbarType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CMauiScrollbar*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CMauiText*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CMauiText* moho::SCR_FromLua_CMauiText(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const mauiTextType = CachedCMauiTextType();
  const gpg::RRef upcast = mauiTextType ? gpg::REF_UpcastPtr(sourceRef, mauiTextType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CMauiText*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CMauiControl*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CMauiControl* moho::SCR_FromLua_CMauiControl(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const mauiControlType = CachedCMauiControlType();
  const gpg::RRef upcast = mauiControlType ? gpg::REF_UpcastPtr(sourceRef, mauiControlType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CMauiControl*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CMauiEdit*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CMauiEdit* moho::SCR_FromLua_CMauiEdit(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const mauiEditType = CachedCMauiEditType();
  const gpg::RRef upcast = mauiEditType ? gpg::REF_UpcastPtr(sourceRef, mauiEditType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CMauiEdit*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CMauiBitmap*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CMauiBitmap* moho::SCR_FromLua_CMauiBitmap(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const mauiBitmapType = CachedCMauiBitmapType();
  const gpg::RRef upcast = mauiBitmapType ? gpg::REF_UpcastPtr(sourceRef, mauiBitmapType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CMauiBitmap*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CMauiFrame*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CMauiFrame* moho::SCR_FromLua_CMauiFrame(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const frameType = CachedCMauiFrameType();
  const gpg::RRef upcast = frameType ? gpg::REF_UpcastPtr(sourceRef, frameType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CMauiFrame*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `CMauiLuaDragger*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
CMauiLuaDragger* moho::SCR_FromLua_CMauiLuaDragger(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RType* const draggerType = CachedCMauiLuaDraggerType();
  const gpg::RRef upcast = draggerType ? gpg::REF_UpcastPtr(sourceRef, draggerType) : gpg::RRef{};
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<CMauiLuaDragger*>(upcast.mObj);
}

Entity* moho::SCR_FromLua_Entity(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  LuaPlus::LuaState* activeState = state;
  if (!activeState) {
    activeState = object.GetActiveState();
  }

  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(activeState ? activeState->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(activeState ? activeState->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<Entity>());
  if (!upcast.mObj) {
    luaL_error(activeState ? activeState->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<Entity*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `Entity*`; raises Lua errors for missing payload or wrong runtime type, and
 * returns nullptr for destroyed game objects.
 */
Entity* moho::SCR_FromLua_EntityOpt(
  const LuaPlus::LuaObject& object
)
{
  LuaPlus::LuaState* const activeState = object.GetActiveState();

  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(activeState ? activeState->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<Entity>());
  if (!upcast.mObj) {
    luaL_error(activeState ? activeState->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<Entity*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `ReconBlip*` and raises Lua
 * errors for missing, destroyed, or type-mismatched game objects.
 */
ReconBlip* moho::SCR_FromLua_ReconBlip(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<ReconBlip>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<ReconBlip*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `Entity*` without raising Lua
 * errors; returns nullptr for missing, destroyed, or type-mismatched values.
 */
Entity* moho::SCR_FromLuaNoError_Entity(
  const LuaPlus::LuaObject& object
)
{
  CScriptObject* const scriptObject = SCR_GetScriptObjectFromLuaObject(object);
  if (!scriptObject) {
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<Entity>());
  if (!upcast.mObj) {
    return nullptr;
  }

  return static_cast<Entity*>(upcast.mObj);
}

Projectile* moho::SCR_FromLua_Projectile(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<Projectile>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<Projectile*>(upcast.mObj);
}

/**
 * Converts one Lua `_c_object` payload to `Projectile*`; raises Lua errors for missing payload or wrong runtime type,
 * and returns nullptr for destroyed game objects.
 */
Projectile* moho::SCR_FromLua_ProjectileOpt(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<Projectile>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<Projectile*>(upcast.mObj);
}

Prop* moho::SCR_FromLua_Prop(
  const LuaPlus::LuaObject& object,
  LuaPlus::LuaState* const state
)
{
  CScriptObject** const scriptObjectSlot = moho::SCR_ScriptObjectSlot(object);
  if (!scriptObjectSlot) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kExpectedGameObjectError);
    return nullptr;
  }

  CScriptObject* const scriptObject = *scriptObjectSlot;
  if (!scriptObject) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kDestroyedGameObjectError);
    return nullptr;
  }

  const gpg::RRef sourceRef = SCR_MakeScriptObjectRef(scriptObject);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(sourceRef, gpg::RTypeOf<Prop>());
  if (!upcast.mObj) {
    luaL_error(state ? state->GetActiveCState() : nullptr, kIncorrectGameObjectTypeError);
    return nullptr;
  }

  return static_cast<Prop*>(upcast.mObj);
}

gpg::RRef moho::SCR_MakeScriptObjectRef(
  CScriptObject* object
)
{
  gpg::RRef out{};
  out = gpg::MakeRRef<moho::CScriptObject>(object);
  return out;
}

CScriptEvent* moho::SCR_UpCastScriptEventUnsafe(
  const gpg::RRef& source
)
{
  const gpg::RRef upcast = gpg::REF_UpcastPtr(source, gpg::RTypeOf<CScriptEvent>());
  return static_cast<CScriptEvent*>(upcast.mObj);
}

CScriptEvent* moho::SCR_GetScriptEventFromLuaObject(
  const LuaPlus::LuaObject& object
)
{
  CScriptObject* const scriptObject = SCR_GetScriptObjectFromLuaObject(object);
  if (!scriptObject) {
    return nullptr;
  }

  const gpg::RRef ref = SCR_MakeScriptObjectRef(scriptObject);
  return SCR_UpCastScriptEventUnsafe(ref);
}

/**
 * Pre-registers `CScriptEvent` reflected type descriptor.
 */
void moho::register_CScriptEventTypeInfo()
{
  (void)PreRegisterCScriptEventTypeInfo();
}

void CScriptEventTypeInfo::AddBase_CScriptObject(
  gpg::RType* const typeInfo
)
{
  gpg::RType* const scriptObjectType = gpg::RTypeOf<CScriptObject>();
  gpg::AddReflectedBaseType(typeInfo, scriptObjectType, gpg::BaseSubobjectOffset<CScriptEvent, CScriptObject>());
}

void CScriptEventTypeInfo::AddBase_CTaskEvent(
  gpg::RType* const typeInfo
)
{
  gpg::AddReflectedBase<CTaskEvent>(typeInfo);
}

CScriptEventTypeInfo::~CScriptEventTypeInfo() = default;

const char* CScriptEventTypeInfo::GetName() const
{
  return "CScriptEvent";
}

void CScriptEventTypeInfo::Init()
{
  size_ = sizeof(CScriptEvent);
  (void)ConfigureScriptEventRefCallbacks(this);
  gpg::RType::Init();
  AddBase_CScriptObject(this);
  AddBase_CTaskEvent(this);
  Finish();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CScriptEventTypeInfo_4715db,
  moho::register_CScriptEventTypeInfo
)

GPG_PREREGISTER_INIT(
  PreRegisterCScriptEventTypeInfo_4715db,
  PreRegisterCScriptEventTypeInfo
)

namespace moho
{
  struct CScriptEventSerializer : gpg::SerSaveLoadHelper<CScriptEvent>
  {};
} // namespace moho

namespace
{
  moho::CScriptEventSerializer gCScriptEventSerializer;
} // namespace
