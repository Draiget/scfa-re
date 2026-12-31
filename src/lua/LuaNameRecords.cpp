// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "lua/LuaNameRecords.h"

#include "lua/LuaObject.h"

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <new>

#if INTPTR_MAX != INT32_MAX
namespace moho
{
  extern bool lua_NameRecords; // LuaObjectBaseLib.inl
} // namespace moho

namespace lua::name_records
{
  void Make(
    Proto* const proto
  )
  {
    Free(proto);
    const auto count = static_cast<std::size_t>(std::max(proto->sizek, 0));
    void* const block =
      std::malloc(std::max<std::size_t>(count * (sizeof(SRecord) + sizeof(LuaPlus::TObject)), sizeof(SRecord)));
    if (block == nullptr) {
      throw std::bad_alloc();
    }
    auto* const constants = reinterpret_cast<LuaPlus::TObject*>(static_cast<SRecord*>(block) + count);
    std::copy_n(proto->k, count, constants);
    for (std::size_t index = 0; index < count; ++index) {
      SRecord& record = Of(constants, static_cast<int>(index));
      record = {};
      if (const LuaPlus::TObject& constant = proto->k[index]; constant.tt == LUA_TSTRING && moho::lua_NameRecords) {
        record.name = static_cast<std::uint32_t>(constant.value.b);
        record.hash = static_cast<std::uint32_t>(static_cast<const TString*>(constant.value.p)->hash);
      }
    }
    proto->runConstants = constants;
  }

  void Free(
    Proto* const proto
  ) noexcept
  {
    if (proto->runConstants != nullptr) {
      std::free(reinterpret_cast<SRecord*>(proto->runConstants) - std::max(proto->sizek, 0));
      proto->runConstants = nullptr;
    }
  }
} // namespace lua::name_records
#endif
