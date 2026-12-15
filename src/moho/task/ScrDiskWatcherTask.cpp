// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "ScrDiskWatcherTask.h"

#include <cstdlib>
#include <exception>
#include <string>
#include <stdexcept>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/utils/Global.h"
#include "gpg/core/utils/Logging.h"
#include "lua/LuaObject.h"
#include "lua/LuaTableIterator.h"
#include "moho/misc/FileWaitHandleSet.h"
#include "moho/misc/StatItem.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{

  /**
   * Packs one `ScrDiskWatcherTask*` into reflection lanes, preserving dynamic
   * owner type when the pointer references a derived runtime type.
   */
  [[nodiscard]] gpg::RRef MakeScrDiskWatcherTaskRefImpl(
    ScrDiskWatcherTask* task
  )
  {
    gpg::RRef out{};
    out.mObj = nullptr;
    out.mType = gpg::RTypeOf<ScrDiskWatcherTask>();
    if (!task) {
      return out;
    }

    gpg::RType* dynamicType = gpg::RTypeOf<ScrDiskWatcherTask>();
    try {
      dynamicType = gpg::LookupRType(typeid(*task));
    } catch (...) {
      dynamicType = gpg::RTypeOf<ScrDiskWatcherTask>();
    }

    std::int32_t baseOffset = 0;
    const bool derived = dynamicType->IsDerivedFrom(gpg::RTypeOf<ScrDiskWatcherTask>(), &baseOffset);
    GPG_ASSERT(derived);
    if (!derived) {
      out.mObj = task;
      out.mType = dynamicType;
      return out;
    }

    out.mObj = gpg::CompleteObject(task, baseOffset);
    out.mType = dynamicType;
    return out;
  }

  /**
   * Stores one reflected `ScrDiskWatcherTask` reference into caller-provided
   * output storage.
   */
  gpg::RRef* StoreScrDiskWatcherTaskRef(
    ScrDiskWatcherTask* task,
    gpg::RRef* outRef
  )
  {
    if (outRef == nullptr) {
      return nullptr;
    }

    *outRef = MakeScrDiskWatcherTaskRefImpl(task);
    return outRef;
  }

  /**
   * Constructs and pre-registers the `ScrDiskWatcherTask` runtime type
   * descriptor.
   */
  gpg::RType* RegisterScrDiskWatcherTaskTypeInfo()
  {
    static moho::ScrDiskWatcherTaskTypeInfo sInstance;
    gpg::PreRegisterRType(typeid(ScrDiskWatcherTask), &sInstance);
    return &sInstance;
  }

  /**
   * Maps one event's disk path to its mounted path. The source must not be the output's own buffer:
   * `FILE_ToMountedPath` first assigns the source to the output, and that assign frees the buffer it is reading.
   */
  void ResolvePathForLua(
    const SDiskWatchEvent& event,
    fa::string& normalizedPath
  )
  {
    (void)FILE_ToMountedPath(&normalizedPath, event.mPath.c_str());
  }

  /**
   * Calls Lua callback with `(path, actionCode)` and restores stack top.
   */
  void LuaCallStrInt(
    const LuaPlus::LuaObject& callback,
    const fa::string& path,
    const int actionCode
  )
  {
    lua_State* const activeState = callback.GetActiveCState();
    const int savedTop = lua_gettop(activeState);
    callback.PushStack(activeState);
    lua_pushlstring(activeState, path.c_str(), static_cast<size_t>(path.size()));
    lua_pushnumber(activeState, static_cast<lua_Number>(actionCode));
    lua_call(activeState, 2, 1);
    lua_settop(activeState, savedTop);
  }

  struct ScrDiskWatcherTaskReflectionBootstrap
  {
    ScrDiskWatcherTaskReflectionBootstrap()
    {
      moho::register_ScrDiskWatcherTaskTypeInfo();
    }
  };

  ScrDiskWatcherTaskReflectionBootstrap gScrDiskWatcherTaskReflectionBootstrap{};

} // namespace

/**
 * Registers `ScrDiskWatcherTask` reflected type descriptor.
 */
void moho::register_ScrDiskWatcherTaskTypeInfo()
{
  (void)RegisterScrDiskWatcherTaskTypeInfo();
}

gpg::RType* ScrDiskWatcherTask::sType = nullptr;

ScrDiskWatcherTask::ScrDiskWatcherTask(
  LuaPlus::LuaState* const luaState
)
  : CTask(nullptr, false)
  , mReserved18(0)
  , mLuaState(luaState)
  , mListener(nullptr)
{
  DISK_AddWatchListener(&mListener);
}

ScrDiskWatcherTask::~ScrDiskWatcherTask() {}

int ScrDiskWatcherTask::Execute()
{
  if (!mListener.AnyChangesPending()) {
    return 1;
  }

  LuaPlus::LuaObject watchCallbacks = mLuaState->GetGlobal("__diskwatch");
  if (!watchCallbacks) {
    return 1;
  }

  fa::vector<SDiskWatchEvent> pendingEvents;
  mListener.CopyAndClearPendingChanges(pendingEvents);

  for (const SDiskWatchEvent& event : pendingEvents) {
    fa::string normalizedPath;
    ResolvePathForLua(event, normalizedPath);

    LuaPlus::LuaTableIterator iter(&watchCallbacks, 1);
    while (!iter.m_isDone) {
      LuaPlus::LuaObject callback = iter.GetValue();

      try {
        lua_State* const activeState = callback.GetActiveCState();
        if (!activeState) {
          iter.Next();
          continue;
        }

        const int savedTop = lua_gettop(activeState);
        callback.PushStack(activeState);
        const bool isFunction = lua_isfunction(activeState, -1) != 0;
        lua_settop(activeState, savedTop);

        if (!isFunction) {
          throw std::runtime_error("call");
        }

        LuaCallStrInt(callback, normalizedPath, event.mActionCode);
      } catch (const std::exception& ex) {
        gpg::Warnf("Error handling disk changes: %s", ex.what());
      } catch (...) {
        gpg::Warnf("Error handling disk changes: %s", "unknown exception");
      }

      iter.Next();
    }
  }

  return 1;
}

void ScrDiskWatcherTask::MemberSaveConstructArgs(
  gpg::WriteArchive& archive,
  const int,
  const gpg::RRef&,
  gpg::SerSaveConstructArgsResult& result
)
{
  archive.WritePointer(mLuaState, gpg::TrackedPointerState::Unowned, gpg::RRef{});
  result.SetUnowned(1u);
}

void ScrDiskWatcherTask::MemberConstruct(
  gpg::ReadArchive& archive,
  const int,
  const gpg::RRef&,
  gpg::SerConstructResult& result
)
{
  LuaPlus::LuaState* luaState = nullptr;
  const gpg::RRef owner{};
  archive.ReadPointer(&luaState, &owner);

  gpg::RRef taskRef{};
  (void)StoreScrDiskWatcherTaskRef(new ScrDiskWatcherTask(luaState), &taskRef);
  result.SetUnowned(taskRef, 1u);
}

ScrDiskWatcherTaskTypeInfo::~ScrDiskWatcherTaskTypeInfo() = default;

const char* ScrDiskWatcherTaskTypeInfo::GetName() const
{
  return "ScrDiskWatcherTask";
}

void ScrDiskWatcherTaskTypeInfo::AddBase_CTask(
  gpg::RType* const typeInfo
)
{
  gpg::RType* taskType = CTask::sType;
  if (!taskType) {
    taskType = gpg::RTypeOf<CTask>();
    CTask::sType = taskType;
  }

  gpg::AddReflectedBaseType(typeInfo, taskType);
}

void ScrDiskWatcherTaskTypeInfo::Init()
{
  size_ = sizeof(ScrDiskWatcherTask);
  gpg::RType::Init();
  AddBase_CTask(this);
  Finish();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_ScrDiskWatcherTaskTypeInfo_1d07fe,
  moho::register_ScrDiskWatcherTaskTypeInfo
)

GPG_PREREGISTER_INIT(
  RegisterScrDiskWatcherTaskTypeInfo_1d07fe,
  RegisterScrDiskWatcherTaskTypeInfo
)

namespace moho
{
  struct ScrDiskWatcherTaskSaveConstruct : gpg::SerSaveConstructHelper<ScrDiskWatcherTask>
  {};

  struct ScrDiskWatcherTaskConstruct : gpg::SerConstructHelper<ScrDiskWatcherTask>
  {};
} // namespace moho

namespace
{
  moho::ScrDiskWatcherTaskSaveConstruct gScrDiskWatcherTaskSaveConstruct;

  moho::ScrDiskWatcherTaskConstruct gScrDiskWatcherTaskConstruct;
} // namespace
