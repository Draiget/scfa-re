// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "CCommandTask.h"

#include <cstdint>
#include <cstdlib>
#include <exception>
#include <new>
#include <string>
#include <stdexcept>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/utils/Global.h"
#include "moho/misc/StatItem.h"
#include "moho/sim/Sim.h"
#include "moho/unit/core/Unit.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "gpg/core/reflection/Reflection.h"

using namespace moho;

namespace
{

  bool gCCommandTaskTypeInfoPreregistered = false;

  [[nodiscard]] CCommandTaskTypeInfo* AcquireCCommandTaskTypeInfo()
  {
    static CCommandTaskTypeInfo sInstance;
    if (!gCCommandTaskTypeInfoPreregistered) {
      gpg::PreRegisterRType(typeid(CCommandTask), &sInstance);
      gCCommandTaskTypeInfoPreregistered = true;
    }

    return &sInstance;
  }

  gpg::RRef MakeEAiResultRef(
    EAiResult* const value
  )
  {
    gpg::RRef out{};
    out.mObj = value;
    out.mType = gpg::RTypeOf<EAiResult>();
    return out;
  }

  template <class TObject>
  TObject* ReadTypedPointer(
    gpg::ReadArchive* const archive,
    const gpg::RRef& ownerRef,
    gpg::RType* const expectedType,
    const char* const expectedName
  )
  {
    gpg::TrackedPointerInfo& tracked = gpg::ReadRawPointer(archive, ownerRef);
    if (!tracked.object) {
      return nullptr;
    }

    if (tracked.type == expectedType) {
      return static_cast<TObject*>(tracked.object);
    }

    gpg::RRef source{};
    source.mObj = tracked.object;
    source.mType = tracked.type;

    if (expectedType != nullptr && tracked.type != nullptr) {
      const gpg::RRef upcast = gpg::REF_UpcastPtr(source, expectedType);
      if (upcast.mObj) {
        return static_cast<TObject*>(upcast.mObj);
      }
    }

    const char* const expectedTypeName = expectedType ? expectedType->GetName() : expectedName;
    const char* const actualTypeName = source.GetTypeName();
    const fa::string msg = gpg::STR_Printf(
      "Error detected in archive: expected a pointer to an object of type \"%s\" but got an object of type \"%s\" "
      "instead",
      expectedTypeName ? expectedTypeName : expectedName,
      actualTypeName ? actualTypeName : "null"
    );
    throw std::runtime_error(msg.c_str());
  }

  /**
   * Constructs and preregisters static RTTI descriptor storage for `CCommandTask`.
   */
  gpg::RType* construct_CCommandTaskTypeInfo()
  {
    return AcquireCCommandTaskTypeInfo();
  }

} // namespace

gpg::RType* CCommandTask::sType = nullptr;

/**
 * Base teardown only: `InstanceCounter<CCommandTask>`'s -1, then `CTask`.
 */
CCommandTask::~CCommandTask() {}

int CCommandTask::Execute()
{
  // Reaching here means a subclass did not install its own vtable -- which is
  // what happened to the attack tasks while they carried `CCommandTask` as raw
  // storage instead of a real base, and it aborted the sim thread with no clue
  // as to which task was at fault. Name the object before going down.
  gpg::Warnf(
    "CCommandTask::Execute reached on '%s': that vtable slot is pure in the "
    "binary, so this task type never installed its own Execute.",
    typeid(*this).name()
  );
  std::terminate();
}

/**
 * Initializes a detached command task with explicit unit/sim context.
 */
CCommandTask::CCommandTask(
  Unit* const unit,
  Sim* const sim
)
  : CTask(nullptr, false)
  , mReserved18(0)
  , mUnit(unit)
  , mSim(sim)
  , mTaskState(TASKSTATE_Preparing)
  , mDispatchResult(nullptr)
  , mLinkResult(static_cast<EAiResult>(0))
{}

/**
 * Initializes a detached command task with null context.
 */
CCommandTask::CCommandTask()
  : CTask(nullptr, false)
  , mReserved18(0)
  , mUnit(nullptr)
  , mSim(nullptr)
  , mTaskState(TASKSTATE_Preparing)
  , mDispatchResult(nullptr)
  , mLinkResult(static_cast<EAiResult>(0))
{}

/**
 * Initializes one child command task from `parent` task context, inheriting
 * task-thread/unit/sim lanes and chaining dispatch-result storage.
 */
CCommandTask::CCommandTask(
  CCommandTask* const parent
)
  : CTask(parent ? parent->mOwnerThread : nullptr, parent != nullptr && parent->mOwnerThread != nullptr)
  , mReserved18(0)
  , mUnit(parent ? parent->mUnit : nullptr)
  , mSim(parent ? parent->mSim : nullptr)
  , mTaskState(TASKSTATE_Preparing)
  , mDispatchResult(parent ? &parent->mLinkResult : nullptr)
  , mLinkResult(static_cast<EAiResult>(0))
{

  if (parent) {
    parent->mLinkResult = static_cast<EAiResult>(0);
  }
}

/**
 * Returns the bound command-task unit lane pointer.
 */
Unit* CCommandTask::GetUnit() const noexcept
{
  return mUnit;
}

CCommandTaskTypeInfo::~CCommandTaskTypeInfo() = default;

const char* CCommandTaskTypeInfo::GetName() const
{
  return "CCommandTask";
}

void CCommandTaskTypeInfo::Init()
{
  size_ = sizeof(CCommandTask);
  gpg::RType::Init();
  AddBase_CTask(this);
  Finish();
}

/**
 * Registers `CTask` as the primary base at offset 0.
 */
void CCommandTaskTypeInfo::AddBase_CTask(
  gpg::RType* const typeInfo
)
{
  gpg::AddReflectedBase<CTask>(typeInfo);
}

namespace gpg
{
  /**
   * Builds one typed reflection reference for `moho::CCommandTask*`,
   * preserving dynamic-derived ownership and base-offset adjustment.
   */
  gpg::RRef* RRef_CCommandTask(
    gpg::RRef* const outRef,
    moho::CCommandTask* const value
  )
  {
    return gpg::WriteDerivedRef(outRef, value);
  }
} // namespace gpg

namespace moho
{
  /**
   * Ensures the `CCommandTask` RTTI descriptor is constructed and
   * preregistered.
   */
  void register_CCommandTaskTypeInfo()
  {
    (void)construct_CCommandTaskTypeInfo();
  }
} // namespace moho

namespace
{
  struct CCommandTaskReflectionBootstrap
  {
    CCommandTaskReflectionBootstrap()
    {
      moho::register_CCommandTaskTypeInfo();
    }
  };

  CCommandTaskReflectionBootstrap gCCommandTaskReflectionBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CCommandTaskTypeInfo_7e4818,
  moho::register_CCommandTaskTypeInfo
)

GPG_PREREGISTER_INIT(
  AcquireCCommandTaskTypeInfo_7e4818,
  AcquireCCommandTaskTypeInfo
)

namespace moho
{
  void CCommandTask::MemberDeserialize(
    gpg::ReadArchive* const archive,
    const int,
    const gpg::RRef&
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    const gpg::RRef owner{};
    archive->TrackPointer(MakeEAiResultRef(&mLinkResult));

    gpg::RType* taskType = CTask::sType;
    if (!taskType) {
      taskType = gpg::RTypeOf<CTask>();
      CTask::sType = taskType;
    }
    archive->Read(taskType, static_cast<CTask*>(this), owner);

    mUnit = ReadTypedPointer<Unit>(archive, owner, gpg::RTypeOf<Unit>(), "Unit");
    mSim = ReadTypedPointer<Sim>(archive, owner, gpg::RTypeOf<Sim>(), "Sim");

    int taskState = 0;
    archive->ReadInt(&taskState);
    mTaskState = static_cast<ETaskState>(taskState);

    gpg::RType* aiResultType = gpg::RTypeOf<EAiResult>();
    archive->Read(aiResultType, &mLinkResult, owner);
    mDispatchResult = ReadTypedPointer<EAiResult>(archive, owner, aiResultType, "EAiResult");
  }

  void CCommandTask::MemberSerialize(
    gpg::WriteArchive* const archive,
    const int,
    const gpg::RRef&
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    const gpg::RRef owner{};
    archive->PreCreatedPtr(MakeEAiResultRef(&mLinkResult));

    gpg::RType* taskType = CTask::sType;
    if (!taskType) {
      taskType = gpg::RTypeOf<CTask>();
      CTask::sType = taskType;
    }
    archive->Write(taskType, static_cast<const CTask*>(this), owner);

    gpg::WriteRawPointer(
      archive, gpg::MakeDerivedRef(mUnit, gpg::RTypeOf<Unit>()), gpg::TrackedPointerState::Unowned, owner
    );
    gpg::WriteRawPointer(
      archive, gpg::MakeDerivedRef(mSim, gpg::RTypeOf<Sim>()), gpg::TrackedPointerState::Unowned, owner
    );
    archive->WriteInt(static_cast<int>(mTaskState));

    gpg::RType* const aiResultType = gpg::RTypeOf<EAiResult>();
    archive->Write(aiResultType, &mLinkResult, owner);
    gpg::WriteRawPointer(archive, MakeEAiResultRef(mDispatchResult), gpg::TrackedPointerState::Unowned, owner);
  }
} // namespace moho

namespace moho
{
  struct CCommandTaskSerializer : gpg::SerSaveLoadHelper<CCommandTask>
  {};
} // namespace moho

namespace
{
  moho::CCommandTaskSerializer gCCommandTaskSerializer;
} // namespace
