// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/containers/BVIntSetTypeInfo.h"

#include <typeinfo>

#include "moho/containers/BVIntSet.h"

namespace moho
{
  /**
   * Constructs the descriptor and preregisters it for `BVIntSet` RTTI lookup.
   */
  BVIntSetTypeInfo::BVIntSetTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(BVIntSet), this);
  }

  BVIntSetTypeInfo::~BVIntSetTypeInfo() = default;

  const char* BVIntSetTypeInfo::GetName() const
  {
    return "BVIntSet";
  }

  /**
   * Sets BVIntSet size metadata and finalizes reflection setup.
   */
  void BVIntSetTypeInfo::Init()
  {
    size_ = sizeof(BVIntSet);
    gpg::RType::Init();
    Finish();
  }
} // namespace moho
