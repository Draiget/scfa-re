// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitGetBuiltTask.h"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/utils/Global.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/core/Unit.h"

namespace moho
{
  namespace
  {
    constexpr const char* kAiUnitCommandsPath = "c:\\work\\rts\\main\\code\\src\\sim\\AiUnitCommands.cpp";
  }

  /**
   * Tracks build completion for the owner unit and completes when the unit is
   * mobile and attached to a parent transporter/entity.
   */
  int CUnitGetBuiltTask::Execute()
  {
    if (mTaskState == TASKSTATE_Preparing) {
      if (mUnit->IsBeingBuilt()) {
        return 1;
      }

      if (!mUnit->IsMobile()) {
        return -1;
      }

      mTaskState = TASKSTATE_Waiting;
    } else if (mTaskState != TASKSTATE_Waiting) {
      gpg::HandleAssertFailure("Reached the supposably unreachable.", 557, kAiUnitCommandsPath);
    }

    return (mUnit->mAttachInfo.GetAttachTargetEntity() != nullptr) ? 1 : -1;
  }

  CUnitGetBuiltTask::CUnitGetBuiltTask()
    : CCommandTask()
  {}

  /**
   * Constructs one built-task child lane from parent command-dispatch context.
   */
  CUnitGetBuiltTask::CUnitGetBuiltTask(
    CCommandTask* const parent
  )
    : CCommandTask(parent)
  {}

  /**
   * Runs `CCommandTask` teardown for the built-task lane; there is no extra
   * derived state to release.
   */
  CUnitGetBuiltTask::~CUnitGetBuiltTask() = default;
} // namespace moho

namespace
{

} // namespace

namespace moho
{
  /**
   * Loads the `CCommandTask` base; the derived class adds no archived fields.
   * Inlined into `gpg::SerSaveLoadHelper<CUnitGetBuiltTask>::Deserialize`.
   */
  void CUnitGetBuiltTask::MemberDeserialize(
    gpg::ReadArchive* const archive,
    const int,
    const gpg::RRef& ownerRef
  )
  {
    archive->Read(gpg::RTypeOf<moho::CCommandTask>(), static_cast<CCommandTask*>(this), ownerRef);
  }

  /**
   * Saves the `CCommandTask` base. Inlined into
   * `gpg::SerSaveLoadHelper<CUnitGetBuiltTask>::Serialize`.
   */
  void CUnitGetBuiltTask::MemberSerialize(
    gpg::WriteArchive* const archive,
    const int,
    const gpg::RRef& ownerRef
  ) const
  {
    archive->Write(gpg::RTypeOf<moho::CCommandTask>(), static_cast<const CCommandTask*>(this), ownerRef);
  }
} // namespace moho

namespace moho
{
  struct CUnitGetBuiltTaskSerializer : gpg::SerSaveLoadHelper<CUnitGetBuiltTask>
  {};
} // namespace moho

namespace
{
  moho::CUnitGetBuiltTaskSerializer gCUnitGetBuiltTaskSerializer;
} // namespace
