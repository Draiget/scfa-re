// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitWaitForFerryTask.h"

#include <cstddef>
#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/Rect2.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/Reflection.h"
#include "moho/ai/IAiCommandDispatchImpl.h"
#include "moho/containers/SCoordsVec2.h"
#include "moho/entity/Entity.h"
#include "moho/sim/CArmyImpl.h"
#include "moho/sim/SFootprint.h"
#include "moho/sim/SOCellPos.h"
#include "moho/unit/core/IUnit.h"
#include "moho/unit/core/Unit.h"
#include "moho/unit/tasks/CUnitCallTransport.h"
#include "moho/unit/tasks/CUnitMoveTask.h"
#include "moho/sim/SimSharedField.h"

namespace
{
  constexpr std::uint64_t kUnitStateMaskWaitForFerry = (1ull << 21);

  // Advances a wait-for-ferry task state by one step.
  [[nodiscard]] moho::ETaskState NextTaskState(
    const moho::ETaskState state
  ) noexcept
  {
    return static_cast<moho::ETaskState>(static_cast<std::int32_t>(state) + 1);
  }

} // namespace

namespace moho
{
  gpg::RType* CUnitWaitForFerryTask::sType = nullptr;

  /**
   * `CUnitWaitForFerryTaskTypeInfo::NewRef` and its `CtrRef` sibling: dispatch lane, ferry link and the whole move goal
   * cleared to zero. Default-constructs one task for the reflection factory.
   */
  CUnitWaitForFerryTask::CUnitWaitForFerryTask()
  {
    mDispatch = nullptr;
    mFerryUnit = WeakPtr<Unit>{};
    mMoveGoal = SNavGoal{};
  }

  /**
   * Initializes wait-for-ferry task state from dispatch context, stores ferry unit weak-link ownership, snapshots move
   * goal payload, and sets owner unit focus/state for ferry assignment.
   */
  CUnitWaitForFerryTask::CUnitWaitForFerryTask(
    Unit* const ferryUnit,
    IAiCommandDispatchImpl* const dispatch,
    const SNavGoal& moveGoal
  )
    : CCommandTask(static_cast<CCommandTask*>(dispatch))
    , mDispatch(dispatch)
    , mFerryUnit()
    , mMoveGoal(moveGoal)
  {
    mFerryUnit.Set(ferryUnit);

    Unit* const ownerUnit = mUnit;
    if (ownerUnit != nullptr) {
      SIM_SharedWrite(
        ownerUnit->mUnitVarDat.mUnitStates, ownerUnit->mUnitVarDat.mUnitStates | kUnitStateMaskWaitForFerry
      );
      ownerUnit->SetFocusEntity(ferryUnit);
    }
  }

  /**
   * Clears owner assigned-transport/focus weak-link lanes, frees pending
   * occupancy-grid reservation, and drops wait-for-ferry state ownership.
   */
  CUnitWaitForFerryTask::~CUnitWaitForFerryTask()
  {
    Unit* const ownerUnit = mUnit;
    if (ownerUnit != nullptr) {
      ownerUnit->AssignedTransportRef.UnlinkFromOwnerChain();
      ownerUnit->SetFocusEntity(nullptr);
      ownerUnit->FreeOgridRect();
      SIM_SharedWrite(
        ownerUnit->mUnitVarDat.mUnitStates, ownerUnit->mUnitVarDat.mUnitStates & ~kUnitStateMaskWaitForFerry
      );
    }

    mFerryUnit.UnlinkFromOwnerChain();
  }

  /**
   * Per-tick state machine for the wait-for-ferry command lane. Preface: resolve `mFerryUnit` to a live `Unit*`; if the
   * ferry weak slot is empty/sentinel, or the resolved unit is dead, abort with -1.
   */
  int CUnitWaitForFerryTask::Execute()
  {
    Unit* const ferryUnit = mFerryUnit.GetObjectPtr();
    if (ferryUnit == nullptr || ferryUnit->IsDead()) {
      return -1;
    }

    switch (mTaskState) {
    case TASKSTATE_Preparing: {
      moho::math::Vector3f targetPos = ferryUnit->GetPosition();

      CArmyImpl* const ownerArmy = mUnit->ArmyRef;
      const bool useWholeMap = (ownerArmy != nullptr) ? ownerArmy->UseWholeMap() : false;

      gpg::Rect2f skirtRect = ferryUnit->GetSkirtRect();
      (void)mUnit->PrepareMove(0, &targetPos, &skirtRect, useWholeMap);

      const SCoordsVec2 reserveCenterXZ{targetPos.x, targetPos.z};
      gpg::Rect2i reserveRect{};
      (void)COORDS_ToGridRect(&reserveRect, reserveCenterXZ, mUnit->GetFootprint());
      mUnit->ReserveOgridRect(reserveRect);

      const SOCellPos destCell = mUnit->GetFootprint().ToCellPos(targetPos);
      NewMoveTask(SNavGoal(destCell), mDispatch, 0, nullptr, 0);

      mTaskState = NextTaskState(mTaskState);
      return 1;
    }

    case TASKSTATE_Waiting: {
      mUnit->FreeOgridRect();
      mTaskState = NextTaskState(mTaskState);
      return 0;
    }

    case TASKSTATE_Starting: {
      bool shouldStartTransport = false;
      if (!mUnit->IsUnitState(UNITSTATE_Attached)) {
        if (Unit* const assignedFerry = mUnit->GetFerryUnit(); assignedFerry != nullptr) {
          if (assignedFerry->Entity::IsInCategory("TRANSPORTATION")) {
            shouldStartTransport = true;
          }
        }
      }

      if (!shouldStartTransport) {
        return 10;
      }

      Unit* const assignedFerry = mUnit->GetFerryUnit();
      NewCallTransportCommand(mDispatch, assignedFerry);
      mTaskState = NextTaskState(mTaskState);
      return 1;
    }

    case TASKSTATE_Processing: {
      if (mUnit->GetTransportedBy() == nullptr) {
        return -1;
      }
      return 10;
    }

    default:
      return 10;
    }
  }

  /**
   * Allocates one wait-for-ferry task object and forwards dispatch, move-goal,
   * and ferry-unit context into in-place construction.
   */
  CUnitWaitForFerryTask* CUnitWaitForFerryTask::Create(
    IAiCommandDispatchImpl* const dispatch,
    const SNavGoal& moveGoal,
    Unit* const ferryUnit
  )
  {
    void* const storage = ::operator new(sizeof(CUnitWaitForFerryTask));
    if (!storage) {
      return nullptr;
    }

    try {
      return ::new (storage) CUnitWaitForFerryTask(ferryUnit, dispatch, moveGoal);
    } catch (...) {
      ::operator delete(storage);
      throw;
    }
  }

  /**
   * Writes wait-for-ferry task state to an archive in binary lane order: 1. base `CCommandTask` subobject (by reflected
   * type). 2. raw `CCommandTask* mDispatch` as `unowned` tracked-pointer. 3.
   */
  void CUnitWaitForFerryTask::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    if (archive == nullptr) {
      return;
    }

    const gpg::RRef ownerRef{};
    archive->Write(gpg::RTypeOf<moho::CCommandTask>(), static_cast<const CCommandTask*>(this), ownerRef);

    gpg::RRef dispatchRef{};
    (void)gpg::RRef_CCommandTask(&dispatchRef, static_cast<CCommandTask*>(mDispatch));
    gpg::WriteRawPointer(archive, dispatchRef, gpg::TrackedPointerState::Unowned, ownerRef);

    archive->Write(gpg::RTypeOf<moho::WeakPtr<moho::Unit>>(), &mFerryUnit, ownerRef);
    archive->Write(gpg::RTypeOf<moho::SNavGoal>(), &mMoveGoal, ownerRef);
  }

  /**
   * Loads wait-for-ferry task state from an archive in binary lane order: 1. base `CCommandTask` subobject (by
   * reflected type). 2. raw `CCommandTask* mDispatch` via `ReadPointer_CCommandTask`. 3.
   */
  void CUnitWaitForFerryTask::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    if (archive == nullptr) {
      return;
    }

    const gpg::RRef ownerRef{};
    archive->Read(gpg::RTypeOf<moho::CCommandTask>(), static_cast<CCommandTask*>(this), ownerRef);

    // Dispatch back-pointer arrives as an unowned tracked pointer. Because
    // `IAiCommandDispatchImpl` has `CCommandTask` as its first base.
    SCFA_LAYOUT_ASSERT(
      offsetof(CUnitWaitForFerryTask, mDispatch) == 0x30, "CUnitWaitForFerryTask::mDispatch offset must be 0x30"
    );
    {
      CCommandTask* value = nullptr;
      archive->ReadPointer(&value, &ownerRef);
      mDispatch = static_cast<decltype(mDispatch)>(value);
    }

    archive->Read(gpg::RTypeOf<moho::WeakPtr<moho::Unit>>(), &mFerryUnit, ownerRef);
    archive->Read(gpg::RTypeOf<moho::SNavGoal>(), &mMoveGoal, ownerRef);
  }
} // namespace moho

namespace
{

} // namespace

namespace gpg
{

} // namespace gpg

namespace moho
{
  struct CUnitWaitForFerryTaskSerializer : gpg::SerSaveLoadHelper<CUnitWaitForFerryTask>
  {};
} // namespace moho

namespace
{
  moho::CUnitWaitForFerryTaskSerializer gCUnitWaitForFerryTaskSerializer;
} // namespace
