// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "ArchiveSerialization.h"

#include <cstddef>
#include <cstdint>
#include <list>
#include <map>
#include <new>
#include <typeinfo>
#include <utility>
#include <vector>

#include "TrackedPointerIndex.h"
#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/reflection/SerializationError.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "moho/animation/IAniManipulator.h"
#include "moho/audio/CSndParams.h"
#include "moho/entity/PositionHistory.h"
#include "moho/render/CDecalHandle.h"
#include "moho/resource/blueprints/RMeshBlueprint.h"
#include "moho/sim/RRuleGameRules.h"
#include "moho/sim/SPhysBody.h"
#include "moho/sim/SPhysConstants.h"
#include "gpg/core/utils/SharedPtrUtils.h"
#include "gpg/core/utils/Global.h"
#include "lua/LuaObject.h"
#include "lua/LuaPrimitives.h"
#include "moho/ai/EFormationdStatusTypeInfo.h"
#include "moho/ai/CAiBrain.h"
#include "moho/ai/CAiPersonality.h"
#include "moho/ai/CAiFormationInstance.h"
#include "moho/ai/CAiPathFinder.h"
#include "moho/ai/CAiPathSpline.h"
#include "moho/ai/IAiAttacker.h"
#include "moho/ai/IAiBuilder.h"
#include "moho/ai/IAiCommandDispatch.h"
#include "moho/ai/IAiFormationDB.h"
#include "moho/ai/IAiNavigator.h"
#include "moho/ai/IAiReconDB.h"
#include "moho/ai/IAiSiloBuild.h"
#include "moho/ai/IAiSteering.h"
#include "moho/ai/IAiTransport.h"
#include "moho/ai/IFormationInstance.h"
#include "moho/ai/IFormationInstanceCountedPtrReflection.h"
#include "moho/animation/CAniActor.h"
#include "moho/animation/CAniSkel.h"
#include "moho/animation/CAniPose.h"
#include "moho/audio/ISoundManager.h"
#include "moho/command/CCommandDb.h"
#include "moho/debug/RDebugOverlay.h"
#include "moho/entity/CTextureScroller.h"
#include "moho/entity/CollisionBeamEntity.h"
#include "moho/entity/ECollisionBeamEvent.h"
#include "moho/entity/Entity.h"
#include "moho/entity/Motor.h"
#include "moho/entity/EntityDb.h"
#include "moho/entity/intel/CIntelPosHandle.h"
#include "moho/entity/Shield.h"
#include "moho/entity/REntityBlueprintTypeInfo.h"
#include "moho/effects/rendering/CEffectImpl.h"
#include "moho/effects/rendering/IEffectManager.h"
#include "moho/misc/CEconomyEvent.h"
#include "moho/misc/Listener.h"
#include "moho/misc/LaunchInfoBase.h"
#include "moho/misc/Stats.h"
#include "moho/path/PathTables.h"
#include "moho/particles/SWorldBeam.h"
#include "moho/render/CDecalBuffer.h"
#include "moho/resource/ISimResources.h"
#include "moho/resource/CParticleTextureReflection.h"
#include "moho/resource/RScaResource.h"
#include "moho/resource/RScmResource.h"
#include "moho/resource/blueprints/REmitterBlueprint.h"
#include "moho/resource/blueprints/RProjectileBlueprint.h"
#include "moho/resource/blueprints/RTrailBlueprint.h"
#include "moho/path/IPathTraveler.h"
#include "moho/sim/CArmyStats.h"
#include "moho/sim/CDamage.h"
#include "moho/sim/CEconStorage.h"
#include "moho/sim/CEconomy.h"
#include "moho/sim/CInfluenceMap.h"
#include "moho/sim/CRandomStream.h"
#include "moho/sim/CSquad.h"
#include "moho/sim/CIntelGrid.h"
#include "moho/sim/CWldSession.h"
#include "moho/sim/IdPool.h"
#include "moho/sim/ReconBlip.h"
#include "moho/sim/Sim.h"
#include "moho/sim/SConditionTriggerTypes.h"
#include "moho/task/CCommandTask.h"
#include "moho/task/CTaskThread.h"
#include "moho/unit/EUnitCommandQueueStatus.h"
#include "moho/unit/core/Unit.h"
#include "moho/unit/tasks/CAcquireTargetTask.h"
#include "moho/unit/tasks/CFireWeaponTask.h"
#include "legacy/containers/Tree.h"
#include "ReadArchive.h"
#include "Rect2.h"
#include "String.h"
#include "WriteArchive.h"

using namespace gpg;

namespace
{
  /**
   * The reflected read/write callbacks a type descriptor installs: resolve the
   * cached `RType` for `T`, then hand the object to the archive. MSVC emits one
   * pair per element type.
   */
  template <gpg::RType* (*ResolveType)()>
  gpg::ReadArchive* ReadArchiveObjectOfType(
    gpg::ReadArchive* const archive,
    void* const object,
    const gpg::RRef& ownerRef
  )
  {
    archive->Read(ResolveType(), object, ownerRef);
    return archive;
  }

  /**
   * The write half of the pair above.
   */
  template <gpg::RType* (*ResolveType)()>
  gpg::WriteArchive* WriteArchiveObjectOfType(
    gpg::WriteArchive* const archive,
    const void* const object,
    const gpg::RRef& ownerRef
  )
  {
    archive->Write(ResolveType(), object, ownerRef);
    return archive;
  }

  template <class T>
  [[nodiscard]] gpg::RType* CachedCompatRType()
  {
    static gpg::RType* sType = nullptr;
    if (sType == nullptr) {
      sType = gpg::LookupRType(typeid(T));
    }
    return sType;
  }

  template <class T>
  void SaveContiguousArchiveVectorPayload(
    gpg::WriteArchive* const archive,
    const T* const elements,
    const unsigned int count,
    gpg::RType* const elementType,
    const gpg::RRef& ownerRef
  )
  {
    archive->WriteUInt(count);

    for (unsigned int i = 0; i < count; ++i) {
      archive->Write(elementType, elements + i, ownerRef);
    }
  }

  SCFA_LAYOUT_ASSERT(sizeof(moho::SPathNeighbor) == 0x08, "SPathNeighbor size must be 0x08");

  /**
   * Reflected leaf `RType` descriptor for `std::pair<moho::HPathCell,float>`
   * (`moho::SPathNeighbor`, the `{cell, weight}` neighbour the A* pathfinder
   * reflects for save/load). Matches the same scalar-`RType`-leaf shape as
   * `moho::SCollisionInfoTypeInfo` (CAiPathSpline.h/.cpp) and
   * `SUnitOffsetInfoTypeInfo` (CAiFormationInstance.cpp): only `GetName`/
   * `Init` are overridden - the dtor is the compiler-generated `~RType()`, and
   * `GetLexical`/`SetLexical`/`IsIndexed`/`IsPointer`/`IsEnumType`/ `Finish`
   * keep the `gpg::RType` base implementation.
   */
  class SPathNeighborTypeInfo final : public gpg::RType
  {
  public:
    ~SPathNeighborTypeInfo() override = default;

    [[nodiscard]] const char* GetName() const override
    {
      return "SPathNeighbor";
    }

    void Init() override
    {
      size_ = sizeof(moho::SPathNeighbor);
      gpg::RType::Init();
      Finish();
    }
  };
  SCFA_LAYOUT_ASSERT(sizeof(SPathNeighborTypeInfo) == 0x64, "SPathNeighborTypeInfo size must be 0x64");

  /** Constructs/preregisters RTTI metadata for `std::pair<moho::HPathCell,float>`. */
  [[nodiscard]] gpg::RType* preregister_SPathNeighborTypeInfo()
  {
    static SPathNeighborTypeInfo typeInfo;
    gpg::PreRegisterRType(typeid(std::pair<moho::HPathCell, float>), &typeInfo);
    return &typeInfo;
  }

  /**
   * `HPathCellSerializer`/`PathQueueSerializer`/`PathQueueImplSerializer` moved
   * out of this file (2026-08-25 investigation): each is now a real
   * `gpg::SerHelperBase`-derived class with a genuine `Init()` override. See
   * `moho::HPathCellSerializer` (moho/ai/HPathCellSerializer.h/.cpp) and
   * `PathQueueSerializerHelper` / `PathQueueImplSerializerHelper`
   * (moho/path/PathTables.cpp).
   *
   * `NavPathSerializer` (real ctor `register_NavPathSerializer`, confirmed via
   * vtable_writers class_name `NavPathSerializer@Moho`) is the
   * previously-deferred one from the same investigation.
   *
   * One real, still-open discrepancy this investigation surfaced but did NOT
   * fix (doesn't affect its correctness): `moho::SNavPath`
   * (`moho/ai/IAiNavigator.h`) types its `start`/`finish`/`capacity` triple as
   * `SOCellPos*`, but the RTTI evidence above proves the real element type is
   * `HPathCell`. Both are plain `{int16 x; int16 z;}`-shaped 4-byte cells
   * (`SOCellPos` signed, `HPathCell` unsigned) so the byte layout is identical
   * either way and nothing here is unsafe -- but `SNavPath`'s own typing is
   * very likely a pre-existing naming mistake worth a dedicated pass (would
   * ripple into `AppendCells`/`PrependCells`/`AssignCopy`'s `SOCellPos*`
   * parameters and every caller of those methods, so not rushed here).
   */
  class NavPathSerializer : public gpg::SerHelperBase
  {
  public:
    /**
     * Default-constructs the `gpg::SerHelperBase` base and binds the load/save callback fields. The ctor's atexit
     * target is a plain unlink thunk.
     */
    NavPathSerializer();

    /**
     * Unlinks this helper node from whatever intrusive list it currently
     * sits in and restores a self-linked sentinel state.
     */
    ~NavPathSerializer();

    /**
     * Reads one `std::vector<HPathCell>` payload directly at `objectPtr` through the reflected vector type. `version`
     * and the incoming `ownerRef` are unused.
     */
    static void Deserialize(gpg::ReadArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);

    /**
     * Writes one `std::vector<HPathCell>` payload directly at `objectPtr`
     * through the reflected vector type, mirroring `Deserialize`.
     */
    static void Serialize(gpg::WriteArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);

    /**
     * Lazily resolves the `moho::NavPath` RTTI (registered under `typeid(moho::SNavPath)` by `NavPathTypeInfo`, whose
     * `GetName()` returns `"NavPath"`) and installs load/save callbacks from this helper object into the type.
     */
    void Init() override;

  public:
    gpg::RType::load_func_t mLoadCallback; // +0x0C
    gpg::RType::save_func_t mSaveCallback; // +0x10
  };
  SCFA_LAYOUT_ASSERT(
    offsetof(NavPathSerializer, mLoadCallback) == 0x0C,
    "NavPathSerializer::mLoadCallback offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(NavPathSerializer, mSaveCallback) == 0x10,
    "NavPathSerializer::mSaveCallback offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(sizeof(NavPathSerializer) == 0x14, "NavPathSerializer size must be 0x14");

  NavPathSerializer::NavPathSerializer()
    : mLoadCallback(&NavPathSerializer::Deserialize)
    , mSaveCallback(&NavPathSerializer::Serialize)
  {}

  NavPathSerializer::~NavPathSerializer() = default;

  void NavPathSerializer::Deserialize(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const
  )
  {
    gpg::RType* const type = CachedCompatRType<fa::vector<moho::HPathCell>>();
    const gpg::RRef emptyOwner{};
    archive->Read(type, objectPtr, emptyOwner);
  }

  void NavPathSerializer::Serialize(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const
  )
  {
    gpg::RType* const type = CachedCompatRType<fa::vector<moho::HPathCell>>();
    const gpg::RRef emptyOwner{};
    archive->Write(type, objectPtr, emptyOwner);
  }

  void NavPathSerializer::Init()
  {
    gpg::RType* const type = CachedCompatRType<moho::SNavPath>();
    GPG_ASSERT(type->serLoadFunc_ == nullptr);
    type->serLoadFunc_ = mLoadCallback;
    GPG_ASSERT(type->serSaveFunc_ == nullptr);
    type->serSaveFunc_ = mSaveCallback;
  }

  NavPathSerializer gNavPathSerializerHelper;
  /**
   * `moho::SPathNeighborSerializer`, a
   * `gpg::SerSaveLoadHelper<std::pair<moho::HPathCell,float>>`:
   */
  moho::SPathNeighborSerializer gSPathNeighborSerializerHelper;

} // namespace

// Phase-1 pre-registration: run this descriptor registration ahead of every
// consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_SPathNeighborTypeInfo_a41c9e,
  preregister_SPathNeighborTypeInfo
)

namespace gpg
{
  /**
   * Thin wrapper that materializes a temporary `RRef_Sim` and copies lanes
   * out.
   */
  gpg::RRef* AssignSimRef(
    gpg::RRef* const outRef,
    moho::Sim* const value
  )
  {
    gpg::RRef tmp{};
    tmp = gpg::MakeRRef<moho::Sim>(value);
    outRef->mObj = tmp.mObj;
    outRef->mType = tmp.mType;
    return outRef;
  }

  /**
   * Writes one contiguous `UnitWeaponInfo` payload by saving the element count
   * and each reflected lane in order.
   */
  void SaveFastVectorUnitWeaponInfo(
    gpg::WriteArchive* const archive,
    void* objectPtr,
    int /*version*/,
    gpg::RRef* const ownerRef
  )
  {
    if (archive == nullptr || objectPtr == 0) {
      return;
    }

    const auto& weapons = *static_cast<const gpg::core::FastVector<moho::UnitWeaponInfo>*>(objectPtr);
    SaveContiguousArchiveVectorPayload(
      archive,
      weapons.Data(),
      static_cast<unsigned int>(weapons.Size()),
      CachedCompatRType<moho::UnitWeaponInfo>(),
      ownerRef ? *ownerRef : gpg::RRef{}
    );
  }

  // DB-integrity fix: this file previously carried two more unwired duplicates
  // here, `SaveFastVectorSOffsetInfo` (and using `moho::SUnitOffsetInfo` -- the
  // wrong element type) and `SaveFastVectorSAssignedLocInfo` (and using
  // `moho::SFormationOccupiedSlot` -- also the wrong element type). Both real
  // bodies are `moho::SaveFastVectorSOffsetInfo`/
  // `moho::SaveFastVectorSAssignedLocInfo` in CAiFormationInstance.cpp (using
  // the correctly-named `moho::SOffsetInfo`/`moho::SAssignedLocInfo`), which
  // are also the ones actually wired into `FastVectorUIntReflection.cpp`'s
  // `serSaveFunc_ = &moho::SaveFastVectorSOffsetInfo` /
  // `&moho:: SaveFastVectorSAssignedLocInfo` (`RFastVectorType<...>::Init()`).

  // DB-integrity fix: this file previously carried a second, unwired
  // `SaveFastVectorCPathPoint` here.

  /**
   * Writes one contiguous `vector<SPerArmyReconInfo>` payload by saving the
   * element count and each reflected lane in order.
   */
  void SaveVectorSPerArmyReconInfo(
    gpg::WriteArchive* const archive,
    void* objectPtr,
    int /*version*/,
    gpg::RRef* const ownerRef
  )
  {
    if (archive == nullptr || objectPtr == 0) {
      return;
    }

    const auto* const storage = static_cast<const fa::vector<moho::SPerArmyReconInfo>*>(objectPtr);
    SaveContiguousArchiveVectorPayload(
      archive,
      storage->data(),
      static_cast<unsigned int>(storage->size()),
      CachedCompatRType<moho::SPerArmyReconInfo>(),
      ownerRef ? *ownerRef : gpg::RRef{}
    );
  }

  /**
   * Reads one contiguous `vector<SPerArmyReconInfo>` payload: element count, then that many reflected
   * `moho::SPerArmyReconInfo` values read into a fresh temporary vector.
   */
  void LoadVectorSPerArmyReconInfo(
    gpg::ReadArchive* const archive,
    void* objectPtr,
    int /*version*/,
    gpg::RRef* /*ownerRef*/
  )
  {
    auto* const outVector = static_cast<fa::vector<moho::SPerArmyReconInfo>*>(objectPtr);

    unsigned int count = 0;
    archive->ReadUInt(&count);

    fa::vector<moho::SPerArmyReconInfo> loaded;
    loaded.reserve(count);

    if (!moho::SPerArmyReconInfo::sType) {
      moho::SPerArmyReconInfo::sType = gpg::LookupRType(typeid(moho::SPerArmyReconInfo));
    }

    const gpg::RRef emptyOwner{};
    for (unsigned int i = 0; i < count; ++i) {
      moho::SPerArmyReconInfo element{};
      archive->Read(moho::SPerArmyReconInfo::sType, &element, emptyOwner);
      loaded.push_back(element);
    }

    *outVector = std::move(loaded);
  }

} // namespace gpg

namespace
{
  constexpr const char* kSerializationCppPath =
    "c:\\work\\rts\\main\\code\\src\\libs\\gpgcore\\reflection\\serialization.cpp";

  [[noreturn]] void ThrowSerializationError(
    const char* const message
  )
  {
    throw SerializationError(message ? message : "");
  }

  [[noreturn]] void ThrowSerializationError(
    const fa::string& message
  )
  {
    throw SerializationError(message.c_str());
  }

  const char* SafeTypeName(
    const RType* const type
  )
  {
    return type ? type->GetName() : "null";
  }

} // namespace

/**
 * Transitions one construct-result lane from `RESERVED` to `OWNED`, stores the reflected object reference, and clears
 * the member-load flag when bit 0 in `flags` is set.
 */
void gpg::SerConstructResult::SetOwned(
  const RRef& ref,
  const unsigned int flags
)
{
  if (mInfo.state != TrackedPointerState::Reserved) {
    gpg::HandleAssertFailure("mInfo.mState == RESERVED", 196, kSerializationCppPath);
  }

  mInfo.object = ref.mObj;
  mInfo.type = ref.mType;
  mInfo.state = TrackedPointerState::Owned;
  if ((flags & 1u) != 0u) {
    mLoadMembers = false;
  }
}

/**
 * Transitions one construct-result lane from `RESERVED` to `UNOWNED`, stores the reflected object reference, and clears
 * the member-load flag when bit 0 in `flags` is set.
 */
void gpg::SerConstructResult::SetUnowned(
  const RRef& ref,
  const unsigned int flags
)
{
  if (mInfo.state != TrackedPointerState::Reserved) {
    gpg::HandleAssertFailure("mInfo.mState == RESERVED", 204, kSerializationCppPath);
  }

  mInfo.object = ref.mObj;
  mInfo.type = ref.mType;
  mInfo.state = TrackedPointerState::Unowned;
  if ((flags & 1u) != 0u) {
    mLoadMembers = false;
  }
}

/**
 * Transitions one construct-result lane from `RESERVED` to `SHARED`, stores the reflected object reference lane
 * directly, and clears the member-load flag when bit 0 in `flags` is set.
 */
void gpg::SerConstructResult::SetShared(
  const RRef& ref,
  const unsigned int flags
)
{
  if (mInfo.state != TrackedPointerState::Reserved) {
    gpg::HandleAssertFailure("mInfo.mState == RESERVED", 212, kSerializationCppPath);
  }

  mInfo.object = ref.mObj;
  mInfo.type = ref.mType;
  mInfo.state = TrackedPointerState::Shared;
  if ((flags & 1u) != 0u) {
    mLoadMembers = false;
  }
}

/**
 * Transitions one construct-result lane from `RESERVED` to `SHARED`, takes a reference on `object` and stores it as the
 * reflected object, and clears the member-load flag when bit 0 in `flags` is set.
 */
void gpg::SerConstructResult::SetShared(
  const std::shared_ptr<void>& object,
  RType* const type,
  const unsigned int flags
)
{
  if (mInfo.state != TrackedPointerState::Reserved) {
    gpg::HandleAssertFailure("mInfo.mState == RESERVED", 220, kSerializationCppPath);
  }

  mInfo.sharedPtr = object;
  mInfo.object = object.get();
  mInfo.type = type;
  mInfo.state = TrackedPointerState::Shared;
  if ((flags & 1u) != 0u) {
    mLoadMembers = false;
  }
}

/**
 * Transitions one save-construct result lane from `RESERVED` to `OWNED`
 * and clears the write-members flag when bit 0 in `flags` is set.
 */
void gpg::SerSaveConstructArgsResult::SetOwned(
  const unsigned int flags
)
{
  if (mOwnership != TrackedPointerState::Reserved) {
    gpg::HandleAssertFailure("mOwnership == RESERVED", 402, kSerializationCppPath);
  }

  mOwnership = TrackedPointerState::Owned;
  if ((flags & 1u) != 0u) {
    mWriteMembers = false;
  }
}

/**
 * Transitions one save-construct result lane from `RESERVED` to `UNOWNED`
 * and clears the write-members flag when bit 0 in `flags` is set.
 */
void gpg::SerSaveConstructArgsResult::SetUnowned(
  const unsigned int flags
)
{
  if (mOwnership != TrackedPointerState::Reserved) {
    gpg::HandleAssertFailure("mOwnership == RESERVED", 409, kSerializationCppPath);
  }

  mOwnership = TrackedPointerState::Unowned;
  if ((flags & 1u) != 0u) {
    mWriteMembers = false;
  }
}

/**
 * Transitions one save-construct result lane from `RESERVED` to `SHARED`
 * and clears the write-members flag when bit 0 in `flags` is set.
 */
void gpg::SerSaveConstructArgsResult::SetShared(
  const unsigned int flags
)
{
  if (mOwnership != TrackedPointerState::Reserved) {
    gpg::HandleAssertFailure("mOwnership == RESERVED", 416, kSerializationCppPath);
  }

  mOwnership = TrackedPointerState::Shared;
  if ((flags & 1u) != 0u) {
    mWriteMembers = false;
  }
}

/**
 * Writes tracked-pointer token payload and serializes newly seen pointees.
 */
void gpg::WriteRawPointer(
  WriteArchive* const archive,
  const RRef& objectRef,
  const TrackedPointerState state,
  const RRef& ownerRef
)
{
  if (!archive) {
    ThrowSerializationError("Error while creating archive: null WriteArchive.");
  }

  if (!objectRef.mObj) {
    archive->WriteMarker(std::to_underlying(ArchiveToken::NullPointer));
    return;
  }

  // Added in our engine implementation: a fast archive keeps these in a hash index (see
  // TrackedPointerIndex).
  TrackedPointerIndex* const fastRefs = archive->mFastObjRefs;
  WriteArchive::TrackedPointerRecord* record = nullptr;
  if (fastRefs != nullptr) {
    if (TrackedPointerIndex::Entry* const entry = fastRefs->Find(objectRef)) {
      record = &entry->record;
    }
  } else {
    const auto found = archive->mObjRefs.find(objectRef);
    if (found != archive->mObjRefs.end()) {
      record = &found->second;
    }
  }

  if (record == nullptr) {
    WriteArchive::TrackedPointerRecord fresh{};
    fresh.index = static_cast<int>(fastRefs != nullptr ? fastRefs->Size() : archive->mObjRefs.size());
    fresh.ownership = TrackedPointerState::Reserved;

    if (fastRefs != nullptr) {
      record = &fastRefs->Insert(objectRef, fresh).record;
    } else {
      const auto inserted = archive->mObjRefs.insert({objectRef, fresh});
      record = &inserted.first->second;
    }

    archive->WriteMarker(std::to_underlying(ArchiveToken::NewObject));

    RType* const objectType = objectRef.mType;
    if (!objectType || (!objectType->serConstructFunc_ && !objectType->newRefFunc_)) {
      ThrowSerializationError(STR_Printf(
        "Error while creating archive: encounted a pointer to an object of type \"%s\", but we don't have a "
        "constructor for it.",
        SafeTypeName(objectType)
      ));
    }

    archive->WriteRefCounts(objectType);

    // A type with a save-construct hook writes its own construction arguments
    // here, and may then declare that the member payload must be skipped -- the
    // reader will rebuild the object from those arguments alone. `CSndParams`
    // does exactly that (`SaveConstructArgs` writes one `SParamKey` and calls
    // `SetOwned(1)`), which is why the reader can hand back the one shared
    // descriptor for that key instead of a fresh object.
    SerSaveConstructArgsResult saveResult{};

    if (objectType->serSaveConstructArgsFunc_) {
      objectType->serSaveConstructArgsFunc_(
        archive, objectRef.mObj, objectType->version_, const_cast<RRef*>(&ownerRef), &saveResult
      );
      if (saveResult.mOwnership == TrackedPointerState::Reserved) {
        gpg::HandleAssertFailure("saveConstructArgsResult.mOwnership != RESERVED", 319, kSerializationCppPath);
      }
    } else {
      saveResult.mOwnership = TrackedPointerState::Unowned;
    }

    if (record->ownership != TrackedPointerState::Reserved) {
      gpg::HandleAssertFailure("iter->second.mOwnership == RESERVED", 321, kSerializationCppPath);
    }
    record->ownership = saveResult.mOwnership;

    if (saveResult.mWriteMembers != 0u) {
      if (!objectType->serSaveFunc_) {
        ThrowSerializationError(STR_Printf(
          "Error while creating archive: encounted an object of type \"%s\", but we don't have a save function for it.",
          SafeTypeName(objectType)
        ));
      }

      objectType->serSaveFunc_(archive, objectRef.mObj, objectType->version_, const_cast<RRef*>(&ownerRef));
    }

    archive->WriteMarker(std::to_underlying(ArchiveToken::ObjectTerminator));
  } else {
    if (record->ownership == TrackedPointerState::Reserved) {
      ThrowSerializationError(
        "Error while creating archive: recursively encountered a pointer to an object for which construction data is "
        "still being written"
      );
    }

    archive->WriteMarker(std::to_underlying(ArchiveToken::ExistingPointer));
    archive->WriteInt(record->index);
  }

  if (state == TrackedPointerState::Owned) {
    if (record->ownership != TrackedPointerState::Unowned) {
      // Added in our engine implementation: the type name, to find which
      // pointer is saved twice as owned.
      ThrowSerializationError(
        STR_Printf("Ownership conflict while writing archive (type \"%s\").", SafeTypeName(objectRef.mType))
      );
    }
    record->ownership = TrackedPointerState::Owned;
  } else if (state == TrackedPointerState::Shared) {
    if (record->ownership == TrackedPointerState::Owned) {
      ThrowSerializationError(
        STR_Printf("Shared/owned conflict while writing archive (type \"%s\").", SafeTypeName(objectRef.mType))
      );
    }
    record->ownership = TrackedPointerState::Shared;
  }
}

/**
 * Reads pointer token payload and resolves a tracked pointer reference.
 */
TrackedPointerInfo& gpg::ReadRawPointer(
  ReadArchive* const archive,
  const RRef& ownerRef
)
{
  if (!archive) {
    ThrowSerializationError("Error detected in archive: null ReadArchive.");
  }

  const ArchiveToken token = static_cast<ArchiveToken>(archive->NextMarker());
  if (token == ArchiveToken::NullPointer) {
    archive->mNullTrackedPointer = {};
    return archive->mNullTrackedPointer;
  }

  if (token == ArchiveToken::ExistingPointer) {
    int index = -1;
    archive->ReadInt(&index);

    if (index < 0 || static_cast<size_t>(index) >= archive->mTrackedPtrs.size()) {
      ThrowSerializationError(STR_Printf(
        "Error detected in archive: found a reference to an existing pointer of index %d, but only %d pointers have "
        "been created.",
        index,
        static_cast<int>(archive->mTrackedPtrs.size())
      ));
    }

    TrackedPointerInfo& tracked = archive->mTrackedPtrs[static_cast<size_t>(index)];
    if (tracked.state == TrackedPointerState::Reserved) {
      ThrowSerializationError(
        "Error detected in archive: found a reference to an existing pointer that has not been constructed yet."
      );
    }
    return tracked;
  }

  if (token != ArchiveToken::NewObject) {
    ThrowSerializationError(
      STR_Printf("Error detected in archive: found an invalid token value of %d", std::to_underlying(token))
    );
  }

  // The slot is claimed BEFORE the type handle is read. It matters as soon as
  // construct hooks run: `CSndParams`'s hook reads an `SParamKey` out of the
  // stream, and anything nested in there takes the next index. The writer
  // reserves its index at the same point, so back-references only line up if
  // both sides claim first and fill in after.
  const size_t trackedIndex = archive->mTrackedPtrs.size();
  archive->mTrackedPtrs.push_back(TrackedPointerInfo{});

  const TypeHandle handle = archive->ReadTypeHandle();
  if (!handle.type) {
    ThrowSerializationError("Error detected in archive: null type handle.");
  }

  SerConstructResult constructResult{};

  if (handle.type->serConstructFunc_) {
    handle.type->serConstructFunc_(archive, handle.version, const_cast<RRef*>(&ownerRef), &constructResult);
    if (constructResult.mInfo.state == TrackedPointerState::Reserved) {
      gpg::HandleAssertFailure("constructResult.mInfo.mState != RESERVED", 156, kSerializationCppPath);
    }
  } else {
    if (!handle.type->newRefFunc_) {
      ThrowSerializationError(STR_Printf(
        "Error detected in archive: found a pointer to an object of type \"%s\", but we don't have a constructor for "
        "it.",
        SafeTypeName(handle.type)
      ));
    }

    const RRef objectRef = handle.type->newRefFunc_();
    constructResult.mInfo.object = objectRef.mObj;
    constructResult.mInfo.type = objectRef.mType ? objectRef.mType : handle.type;
    constructResult.mInfo.state = TrackedPointerState::Unowned;
  }

  archive->mTrackedPtrs[trackedIndex] = constructResult.mInfo;

  // A construct hook that rebuilt the object from its own arguments clears this
  // flag, and the member payload it skipped on the way out is not in the stream
  // to be read back.
  if (constructResult.mLoadMembers) {
    if (!handle.type->serLoadFunc_) {
      ThrowSerializationError(STR_Printf(
        "Error detected in archive: found an object of type \"%s\", but we don't have a loader for it.",
        SafeTypeName(handle.type)
      ));
    }

    handle.type->serLoadFunc_(archive, constructResult.mInfo.object, handle.version, const_cast<RRef*>(&ownerRef));
  }

  if (archive->NextMarker() != std::to_underlying(ArchiveToken::ObjectTerminator)) {
    ThrowSerializationError(STR_Printf(
      "Error detected in archive: data for object of type \"%s\" did not terminate properly.", SafeTypeName(handle.type)
    ));
  }

  return archive->mTrackedPtrs[trackedIndex];
}

namespace
{
} // namespace
namespace
{
} // namespace
namespace
{
} // namespace
namespace
{
  /**
   * Writes one intrusive-list-head-adjusted `gpg::RRef_ManyToOneListener_EProjectileImpactEvent` lane as `unowned`
   * tracked-pointer state into one write archive lane.
   */
  void SaveUnownedRawPointerFromManyToOneListener_EProjectileImpactEventIntrusiveHeadLane1_Impl(
    gpg::WriteArchive* archive,
    const moho::ManyToOneBroadcaster<moho::EProjectileImpactEvent>* broadcaster
  )
  {
    // `slot - 4` back to the listener that owns the weak-link head the
    // broadcaster points at; `GetListener()` is that decode, and it also folds
    // in the null/sentinel cases the open-coded form tested by hand.
    moho::ManyToOneListener<moho::EProjectileImpactEvent>* const listener =
      (broadcaster != nullptr) ? broadcaster->GetListener() : nullptr;

    gpg::RRef listenerRef{};
    listenerRef = gpg::MakeRRef<moho::ManyToOneListener<moho::EProjectileImpactEvent>>(listener);
    gpg::WriteRawPointer(archive, listenerRef, gpg::TrackedPointerState::Unowned, gpg::RRef{});
  }

  /**
   * Writes one intrusive-list-head-adjusted `gpg::RRef_ManyToOneListener_ECollisionBeamEvent` lane as `unowned`
   * tracked-pointer state into one write archive lane.
   */
  void SaveUnownedRawPointerFromManyToOneListener_ECollisionBeamEventIntrusiveHeadLane1_Impl(
    gpg::WriteArchive* archive,
    const moho::ManyToOneBroadcaster<moho::ECollisionBeamEvent>* broadcaster
  )
  {
    // `slot - 4` back to the listener that owns the weak-link head the
    // broadcaster points at; `GetListener()` is that decode, and it also folds
    // in the null/sentinel cases the open-coded form tested by hand.
    moho::ManyToOneListener<moho::ECollisionBeamEvent>* const listener =
      (broadcaster != nullptr) ? broadcaster->GetListener() : nullptr;

    gpg::RRef listenerRef{};
    listenerRef = gpg::MakeRRef<moho::ManyToOneListener_ECollisionBeamEvent>(listener);
    gpg::WriteRawPointer(archive, listenerRef, gpg::TrackedPointerState::Unowned, gpg::RRef{});
  }
} // namespace
namespace
{
} // namespace

namespace
{

} // namespace

namespace gpg
{
  /** The real body lives in an anonymous namespace earlier in this TU (around line 6488) so it has internal linkage. */
  void SaveUnownedRawPointerFromManyToOneListener_EProjectileImpactEventIntrusiveHeadLane1(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef*
  )
  {
    const auto* const broadcaster =
      static_cast<const moho::ManyToOneBroadcaster<moho::EProjectileImpactEvent>*>(objectPtr);
    // The object this `serSaveFunc_` receives is the reflected
    // `ManyToOneBroadcaster<EProjectileImpactEvent>` itself (its RType's `size_` is the 8-byte
    // broadcaster), not a raw list-head word.
    ::SaveUnownedRawPointerFromManyToOneListener_EProjectileImpactEventIntrusiveHeadLane1_Impl(archive, broadcaster);
  }

  /**
   * The real body lives in an anonymous namespace earlier in this TU (around line 7684, now suffixed `_Impl`) so it has
   * internal linkage.
   */
  void SaveUnownedRawPointerFromManyToOneListener_ECollisionBeamEventIntrusiveHeadLane1(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef*
  )
  {
    const auto* const broadcaster =
      static_cast<const moho::ManyToOneBroadcaster<moho::ECollisionBeamEvent>*>(objectPtr);
    // The object this `serSaveFunc_` receives is the reflected
    // `ManyToOneBroadcaster<ECollisionBeamEvent>` itself (its RType's `size_` is the 8-byte
    // broadcaster), not a raw list-head word.
    ::SaveUnownedRawPointerFromManyToOneListener_ECollisionBeamEventIntrusiveHeadLane1_Impl(archive, broadcaster);
  }
} // namespace gpg

/**
 * Implements the Lua-visible `serialize.fromstring(str)` entry point: wraps the input string in a `std::stringstream`,
 * builds a `gpg::TextReadArchive` over it via `gpg::CreateTextReadArchive`.
 */
int LuaSerializeFromString(
  lua_State* const L
)
{
  std::size_t length = 0;
  const char* const data = luaL_checklstring(L, 1, &length);

  const std::shared_ptr<std::istream> stream(
    new std::stringstream(std::string(data, length), std::ios_base::in | std::ios_base::out)
  );

  gpg::ReadArchive* const archive = gpg::CreateTextReadArchive(stream);

  lua_settop(L, 0);

  static gpg::RType* sObjectType = nullptr;
  if (sObjectType == nullptr) {
    sObjectType = gpg::LookupRType(typeid(LuaPlus::TObject));
  }

  for (;;) {
    const int top = lua_gettop(L);
    lua_settop(L, top + 1);
    LuaPlus::TObject* const slot = L->top - 1;

    gpg::RRef ownerRef{};
    ownerRef = gpg::MakeRRef<lua_State>(L);

    archive->Read(sObjectType, slot, ownerRef);
    if (slot->tt == 0) {
      break;
    }
  }

  --L->top;
  const int pushedCount = lua_gettop(L);

  if (archive != nullptr) {
    delete archive;
  }

  return pushedCount;
}

/**
 * Implements the Lua-visible `serialize.tostring(...)` entry point, the exact inverse of `serialize.fromstring` above:
 * drops the GC threshold, opens a `gpg::TextWriteArchive` over a fresh `std::stringstream`.
 */
int LuaSerializeToString(
  lua_State* const L
)
{
  lua_setgcthreshold(L, 0);

  const int argumentCount = lua_gettop(L);

  // Operator new(0x88) then basic_stringstream(mode 3). The shared_ptr binds
  // the ostream sub-object at +8 while the control block owns the whole
  // stringstream, so `buffer` stays valid for the str() read below.
  std::stringstream* const buffer = new std::stringstream(std::ios_base::in | std::ios_base::out);
  const std::shared_ptr<std::ostream> stream(buffer);

  gpg::WriteArchive* const archive = gpg::CreateTextWriteArchive(stream);

  static gpg::RType* sObjectType = nullptr;
  if (sObjectType == nullptr) {
    sObjectType = gpg::LookupRType(typeid(LuaPlus::TObject));
  }

  // Walks the argument frame from base upward and stops early on the first slot
  // whose type tag is zero.
  for (int index = 1; index <= argumentCount; ++index) {
    LuaPlus::TObject* const slot = &L->base[index - 1];
    if (slot->tt == 0) {
      break;
    }

    gpg::RRef ownerRef{};
    ownerRef = gpg::MakeRRef<lua_State>(L);

    archive->Write(sObjectType, slot, ownerRef);
  }

  // One trailing write of a null object through a null owner ref. This is the
  // terminator LuaSerializeFromString's loop reads.
  const void* terminator = nullptr;
  const gpg::RRef nullOwnerRef{};
  archive->Write(sObjectType, &terminator, nullOwnerRef);

  // std::stringstream::str(), which forwards to the embedded stringbuf at
  // +0x0C.
  const std::string text = buffer->str();
  lua_pushlstring(L, text.data(), text.size());

  if (archive != nullptr) {
    delete archive;
  }

  return 1;
}

namespace moho
{
  /**
   * Reads the cell through its reflected type, then the weight.
   */
  void SerLoadMembers(
    gpg::ReadArchive* const archive,
    SPathNeighbor& neighbor
  )
  {
    archive->Read(gpg::RTypeOf<HPathCell>(), &neighbor.first, gpg::RRef{});
    archive->ReadFloat(&neighbor.second);
  }

  /**
   * Writes the cell through its reflected type, then the weight.
   */
  void SerSaveMembers(
    gpg::WriteArchive* const archive,
    const SPathNeighbor& neighbor
  )
  {
    archive->Write(gpg::RTypeOf<HPathCell>(), &neighbor.first, gpg::RRef{});
    archive->WriteFloat(neighbor.second);
  }
} // namespace moho
