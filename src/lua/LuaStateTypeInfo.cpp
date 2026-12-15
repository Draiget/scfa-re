// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "lua/LuaStateTypeInfo.h"

#include <typeinfo>

#include "lua/LuaObject.h"

#include "gpg/core/reflection/StaticInitPhase.h"

using namespace LuaPlus;

/**
 * Builds the static descriptor on the first call - construction is what
 * preregisters `LuaState` - and returns it.
 */
gpg::RType* LuaPlus::register_LuaStateTypeInfo()
{
  static LuaStateTypeInfo sInstance;
  return &sInstance;
}

LuaStateTypeInfo::LuaStateTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(LuaState), this);
}

LuaStateTypeInfo::~LuaStateTypeInfo() = default;

const char* LuaStateTypeInfo::GetName() const
{
  return "LuaState";
}

void LuaStateTypeInfo::Init()
{
  size_ = sizeof(LuaState);
  gpg::RType::Init();
  Finish();
}

// Phase-1 pre-registration: publish the descriptor before any consumer calls
// gpg::LookupRType(typeid(LuaState)). See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_LuaStateTypeInfo_bea040,
  LuaPlus::register_LuaStateTypeInfo
)
