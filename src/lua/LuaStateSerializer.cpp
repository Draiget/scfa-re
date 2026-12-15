// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstddef>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/reflection/SerializationError.h"
#include "gpg/core/utils/Global.h"
#include "lua/LuaObject.h"
#include "gpg/core/reflection/Reflection.h"

using namespace LuaPlus;

namespace LuaPlus
{
  void LuaState::MemberDeserialize(
    gpg::ReadArchive* const archive,
    const int,
    const gpg::RRef& ownerRef
  )
  {
    LuaState* rootState = nullptr;
    archive->ReadPointer(&rootState, &ownerRef);

    const gpg::RRef rootThreadRef = gpg::MakeRRef(rootState->m_state);
    lua_State* thread = nullptr;
    archive->ReadPointer(&thread, &rootThreadRef);
    SetState(thread);
  }

  void LuaState::MemberSerialize(
    gpg::WriteArchive* const archive,
    const int,
    const gpg::RRef& ownerRef
  )
  {
    archive->WritePointer(m_rootState, gpg::TrackedPointerState::Unowned, ownerRef);
    archive->WritePointer(m_state, gpg::TrackedPointerState::Unowned, gpg::MakeRRef(m_rootState->m_state));
  }

  void LuaState::MemberConstruct(
    gpg::ReadArchive&,
    const int,
    const gpg::RRef&,
    gpg::SerConstructResult& result
  )
  {
    result.SetUnowned(gpg::MakeRRef(new LuaState(UNBOUND)), 0u);
  }

  void LuaState::MemberSaveConstructArgs(
    gpg::WriteArchive&,
    const int,
    const gpg::RRef&,
    gpg::SerSaveConstructArgsResult& result
  )
  {
    if (m_rootState == this) {
      throw gpg::SerializationError("Consistency check failed: !isMainThread");
    }
    result.SetUnowned(0u);
  }

  struct LuaStateSaveConstruct : gpg::SerSaveConstructHelper<LuaState>
  {};

  struct LuaStateConstruct : gpg::SerConstructHelper<LuaState>
  {};
} // namespace LuaPlus

namespace
{
  LuaStateSaveConstruct gLuaStateSaveConstruct;

  LuaStateConstruct gLuaStateConstruct;

} // namespace

namespace LuaPlus
{
  struct LuaStateSerializer : gpg::SerSaveLoadHelper<LuaState>
  {};
} // namespace LuaPlus

namespace
{
  LuaPlus::LuaStateSerializer gLuaStateSerializer;
} // namespace
