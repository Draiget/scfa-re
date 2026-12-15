// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/serialization/PrefetchHandleBaseTypeInfo.h"

#include <typeinfo>

#include "moho/serialization/PrefetchHandleBase.h"

namespace moho
{
  PrefetchHandleBaseTypeInfo::PrefetchHandleBaseTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(PrefetchHandleBase), this);
  }

  PrefetchHandleBaseTypeInfo::~PrefetchHandleBaseTypeInfo() = default;

  const char* PrefetchHandleBaseTypeInfo::GetName() const
  {
    return "PrefetchHandleBase";
  }

  void PrefetchHandleBaseTypeInfo::Init()
  {
    size_ = sizeof(PrefetchHandleBase);
    gpg::RType::Init();
    Finish();
  }
} // namespace moho
