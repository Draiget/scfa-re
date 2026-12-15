// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include "legacy/containers/String.h"
#include "moho/audio/CSndParams.h"
#include "moho/containers/TDatList.h"
#include "moho/entity/SSTIEntityVariableData.h"
#include "moho/mesh/Mesh.h"
#include "moho/misc/WeakObject.h"
#include "moho/render/camera/VTransform.h"
#include "moho/misc/WeakObject.h"
#include "moho/vision/VisionDB.h"
#include "moho/math/Box3.h"

namespace moho
{
  class CWldSession;
  class UserUnit;
  class UserCommandQueue;
  class CAniPose;
  class MeshInstance;
  class CD3DBatchTexture;
  class UserArmy;
  class CSndParams;
  struct REntityBlueprint;

  /**
   * While set, a unit's mesh stays hidden whatever its visibility mode. Drawing
   * only: nothing the sim reads.
   */
  extern bool ed_HideUserUnits;

  class UserEntity : public WeakObject
  {
  public:
    // Weak references use the WeakObject base at +0x08, the entity's only one,
    // so `WeakPtr<UserEntity>` needs no `WeakBase`. The canonical inline
    // attachment vector supplies the original eight-byte alignment, leaving
    // +0x04 as vfptr padding rather than a second weak-reference head.

    /**
     * Initializes runtime links/state, copies create params, seeds variable data,
     * derives owner army/category mask from entity id, then registers in session spatial DB.
     */
    UserEntity(CWldSession& session, const SCreateEntityParams& createParams);

    /**
     * Tears down mesh/pose/runtime links and detaches this user-entity from
     * spatial/auxiliary runtime systems.
     */
    virtual ~UserEntity();

    /**
     * Base user-entity tick hook; default implementation is a no-op.
     */
    virtual void Tick(std::int32_t seqNo);

    /**
     * Returns typed const unit view when this entity is a user-unit.
     */
    [[nodiscard]] virtual const UserUnit* IsUserUnit() const;

    /**
     * Returns typed mutable unit view when this entity is a user-unit.
     */
    [[nodiscard]] virtual UserUnit* IsUserUnit();

    /**
     * Returns model uniform-scale multiplier.
     */
    [[nodiscard]] virtual float GetUniformScale() const;

    /**
     * Returns read-only command queue for this entity.
     */
    [[nodiscard]] virtual const UserCommandQueue* GetCommandQueue() const;

    /**
     * Returns mutable command queue for this entity.
     */
    [[nodiscard]] virtual UserCommandQueue* GetCommandQueue();

    /**
     * Returns read-only factory command queue for this entity.
     */
    [[nodiscard]] virtual const UserCommandQueue* GetFactoryCommandQueue() const;

    /**
     * Returns mutable factory command queue for this entity.
     */
    [[nodiscard]] virtual UserCommandQueue* GetFactoryCommandQueue();

    /**
     * Applies replicated variable snapshot data to the user-entity.
     */
    virtual void UpdateEntityData(const SSTIEntityVariableData& variableData);
#if SCFA_ARCH_64BIT
    /// sim_SyncEntityDelta: the whole record this short one stands for (the copy with `payload` over it), applied.
    void UpdateEntityHotData(const SSTIEntityHotData& payload);
#endif

    /**
     * Added in our engine implementation: `UpdateEntityData` in three steps, so the sync apply
     * (`wld_ParallelSync`) can run the middle one on user workers. `UpdateEntityData` is exactly
     * Begin, Apply, Finish in that order.
     * - Begin works out what changed and does the steps that must precede the assignment: the
     *   focus-army damage notification (UI Lua) and the session's recon-visibility set.
     * - Apply assigns the snapshot and updates the mesh instance; for an update that
     *   `EntityDataUpdateIsLocal` accepts it writes only this entity and its mesh instance.
     * - Finish republishes the spatial bounds and updates visibility and the vision handle.
     */
    struct SEntityDataUpdate
    {
      bool mRequiresMeshRebuild = false;
      bool mScaleChanged = false;
      bool mStanceOrSpatialUpdateNeeded = false;
      bool mMeshBoundsDirty = false;
    };

    [[nodiscard]] SEntityDataUpdate BeginEntityDataUpdate(const SSTIEntityVariableData& variableData);
    void ApplyEntityDataUpdate(const SSTIEntityVariableData& variableData, SEntityDataUpdate& update);
    void FinishEntityDataUpdate(const SSTIEntityVariableData& variableData, const SEntityDataUpdate& update);
    /// Works out, after Apply, the mesh bounds Finish reads (`wld_ParallelSyncPrep`); writes only the mesh instance.
    void PrepareEntityDataFinish(const SEntityDataUpdate& update) const;

    /**
     * Added in our engine implementation: true when Begin and Apply for this snapshot touch nothing outside this
     * entity, its mesh instance and its own pose handles: no mesh rebuild, no change of recon-visibility mode.
     */
    [[nodiscard]] bool EntityDataUpdateIsLocal(const SSTIEntityVariableData& variableData) const;

    /// Added in our engine implementation (wld_SyncPrefetch): asks for the cache lines the sync apply's
    /// main-thread loops read first.
    void PrefetchSync() const noexcept
    {
      __builtin_prefetch(this, 0, 1);
      __builtin_prefetch(&mVariableData.mHealth, 0, 1);
      __builtin_prefetch(&mArmy, 0, 1);
    }

    /// Added in our engine implementation: true when Begin would run the focus-army damage
    /// notification (UI Lua).
    [[nodiscard]] bool EntityDataUpdateRunsLua(const SSTIEntityVariableData& variableData) const;

    /**
     * Updates render visibility state against active intel/view rules.
     */
    virtual void UpdateVisibility();

    /**
     * Destroys this orphan entity when the focus-army lane is invalid/missing, when the entity is on underwater-only
     * layers, or when focus army vision can currently see its world position.
     */
    void OrphanUpdate();

    /**
     * Returns whether UI refresh is requested by replicated state.
     */
    [[nodiscard]] virtual bool RequiresUIRefresh() const;

    /**
     * Returns whether this entity belongs to the SELECTABLE category.
     */
    [[nodiscard]] virtual bool IsSelectable() const;

    /**
     * Returns replicated "being built" state.
     */
    [[nodiscard]] virtual bool IsBeingBuilt() const;

    /**
     * Hook fired when focused army unit damage is detected.
     */
    virtual void NotifyFocusArmyUnitDamaged();

    /**
     * Creates/initializes render mesh instance and animation pose chain.
     */
    virtual void CreateMeshInstance(bool forUnitPose);

    /**
     * Releases mesh instance and animation pose resources.
     */
    virtual void DestroyMeshInstance();

    /**
     * After a mesh rebuild, carries the old mesh's pose into the new mesh's pose when both use one
     * skeleton. Returns whether the skeletons matched.
     */
    [[nodiscard]] static bool
    RestorePoseAfterMeshRebuild(const std::shared_ptr<CAniPose>& destination, const std::shared_ptr<CAniPose>& source);

    /**
     * Returns the current mesh-instance pointer lane.
     */
    [[nodiscard]] MeshInstance* GetMeshInstance() const;

    /**
     * Selects UI selection-bracket texture lane from alliance relation and unit
     * intel-state flags.
     */
    [[nodiscard]] std::shared_ptr<CD3DBatchTexture> GetSelectionBracketTexture(const UserArmy* viewingArmy) const;

    /**
     * Resolves category bitset and tests membership for this entity category id.
     */
    [[nodiscard]] bool IsInCategory(const fa::string& category) const;

    /**
     * Updates cached interpolated transform for `interpolationAlpha` and
     * returns the cached transform by value.
     */
    [[nodiscard]] VTransform GetInterpolatedTransform(float interpolationAlpha) const;

    /**
     * Returns interpolated world-position lanes extracted from
     * `GetInterpolatedTransform(interpolationAlpha)`.
     */
    [[nodiscard]] moho::math::Vector3f GetInterpolatedPosition(float interpolationAlpha) const;

    /**
     * Applies one shared animation pose to both runtime pose lanes, ensures
     * static-pose mesh stance mode, and refreshes spatial-db bounds.
     */
    void SetPose(const std::shared_ptr<CAniPose>& pose);

    /**
     * Resolves the current attachment-parent entity id against the owning
     * session entity map and returns the live parent entity when present.
     */
    [[nodiscard]] UserEntity* GetAttachmentParent();

  public:
    CWldSession* mSession; // 0x0C
    /// The entity's registration in the session's mesh spatial database. The
    /// constructor registers it against `CWldSession + 0x50`
    /// (`SpatialDB_MeshInstance::Register`) with the category routing mask, and
    /// `~SpatialDB_MeshInstance` unregisters it as an ordinary member
    /// destructor.
    SpatialDBEntry<UserEntity> mSpatialDbEntry; // 0x10
    VisionDB::Handle* mVisionHandle;            // 0x18
    std::shared_ptr<CAniPose> mPosePrimary;     // 0x1C
    std::shared_ptr<CAniPose> mPoseSecondary;   // 0x24
    MeshInstance* mMeshInstance;                // 0x2C
    /**
     * The entity's own ambient sound loop, stored inline rather than behind a
     * pointer. `CUserSoundManager::UpdateSoundRequests` takes its address as
     * the `HSndEntityLoop*` argument to `StartEntityLoop` and reads
     * `mLoopIndex == -1` as "this entity's ambient loop is not currently
     * playing".
     *
     * The three lanes were previously modelled as separate fields
     * (`mRuntimeLinkHead` / `mRuntimeSelectionToken` / `mCachedAmbientSound`),
     * which is why the ambient loop had no way to be started: nothing could
     * form the `HSndEntityLoop*` the sound manager needs. They line up exactly:
     * `~UserEntity` drains the handle's weak chain at +0x30, the
     * constructor seeds `mLoopIndex` at +0x34 with -1, and `UpdateEntityData`
     * refreshes `mParams` at +0x38 from the replicated ambient sound.
     */
    HSndEntityLoop mAmbientLoop;           // 0x30
    HSndEntityLoop* mRumbleLoopHandle;     // 0x3C
    std::int32_t mLastFocusDamageGameTick; // 0x40
    SCreateEntityParams mParams;           // 0x44
    SSTIEntityVariableData mVariableData;  // 0x50
    UserArmy* mArmy;                       // 0x120
    VTransform mTransform;                 // 0x124
    float mLastInterpAmt;                  // 0x140
    std::uint8_t mHasInitialUpdate;        // 0x144
    /// Set by `CWldSession::OrphanEntity` when the sim is done with the entity
    /// but the client still has it on screen.
    std::uint8_t mMarkedForDeletion; // 0x145
    std::uint8_t pad_0146_0147[0x02]{};
  };

  SCFA_LAYOUT_ASSERT(sizeof(UserEntity) == 0x148, "UserEntity size must be 0x148");
  SCFA_LAYOUT_ASSERT(offsetof(UserEntity, mSession) == 0x0C, "UserEntity::mSession offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(UserEntity, weakLinkHead_) == 0x08, "UserEntity weak base head offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(UserEntity, mSpatialDbEntry) == 0x10, "UserEntity::mSpatialDbEntry offset must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(UserEntity, mVisionHandle) == 0x18, "UserEntity::mVisionHandle offset must be 0x18");
  SCFA_LAYOUT_ASSERT(offsetof(UserEntity, mPosePrimary) == 0x1C, "UserEntity::mPosePrimary offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(UserEntity, mPoseSecondary) == 0x24, "UserEntity::mPoseSecondary offset must be 0x24");
  SCFA_LAYOUT_ASSERT(offsetof(UserEntity, mMeshInstance) == 0x2C, "UserEntity::mMeshInstance offset must be 0x2C");
  SCFA_LAYOUT_ASSERT(offsetof(UserEntity, mAmbientLoop) == 0x30, "UserEntity::mAmbientLoop offset must be 0x30");
  SCFA_LAYOUT_ASSERT(
    offsetof(UserEntity, mAmbientLoop) + offsetof(HSndEntityLoop, mLoopIndex) == 0x34,
    "UserEntity::mAmbientLoop.mLoopIndex must land at 0x34"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserEntity, mAmbientLoop) + offsetof(HSndEntityLoop, mParams) == 0x38,
    "UserEntity::mAmbientLoop.mParams must land at 0x38"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserEntity, mRumbleLoopHandle) == 0x3C,
    "UserEntity::mRumbleLoopHandle offset must be 0x3C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserEntity, mLastFocusDamageGameTick) == 0x40,
    "UserEntity::mLastFocusDamageGameTick offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(offsetof(UserEntity, mParams) == 0x44, "UserEntity::mParams offset must be 0x44");
  SCFA_LAYOUT_ASSERT(offsetof(UserEntity, mVariableData) == 0x50, "UserEntity::mVariableData offset must be 0x50");
  SCFA_LAYOUT_ASSERT(offsetof(UserEntity, mArmy) == 0x120, "UserEntity::mArmy offset must be 0x120");
  SCFA_LAYOUT_ASSERT(offsetof(UserEntity, mTransform) == 0x124, "UserEntity::mTransform offset must be 0x124");
  SCFA_LAYOUT_ASSERT(offsetof(UserEntity, mLastInterpAmt) == 0x140, "UserEntity::mLastInterpAmt offset must be 0x140");
  SCFA_LAYOUT_ASSERT(
    offsetof(UserEntity, mHasInitialUpdate) == 0x144,
    "UserEntity::mHasInitialUpdate offset must be 0x144"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserEntity, mMarkedForDeletion) == 0x145,
    "UserEntity::mMarkedForDeletion offset must be 0x145"
  );
} // namespace moho
