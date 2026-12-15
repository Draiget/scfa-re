// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "moho/lua/CScrLuaInitForm.h"
#include "moho/lua/CScrLuaObjectFactory.h"

namespace moho
{
  class CScrLuaBaseClassSpec : public CScrLuaInitForm
  {
  public:
    /**
     * Creates a base-class spec form with fixed symbol name "base" and two factory references.
     */
    CScrLuaBaseClassSpec(
      CScrLuaInitFormSet& set,
      CScrLuaObjectFactory* derivedClassFactory,
      CScrLuaObjectFactory* baseClassFactory,
      const char* groupName,
      const char* docString
    );

    /**
     * Copy-constructs base-class spec metadata and both factory pointers.
     */
    CScrLuaBaseClassSpec(const CScrLuaBaseClassSpec& other);

    /**
     * Appends the base class object into the derived class base-list table.
     */
    void Run(LuaPlus::LuaState* state) override;

  public:
    CScrLuaObjectFactory* mDerivedClassFactory; // +0x14
    CScrLuaObjectFactory* mBaseClassFactory;    // +0x18
  };
  SCFA_LAYOUT_ASSERT(
    offsetof(CScrLuaBaseClassSpec, mDerivedClassFactory) == 0x14,
    "CScrLuaBaseClassSpec::mDerivedClassFactory offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CScrLuaBaseClassSpec, mBaseClassFactory) == 0x18,
    "CScrLuaBaseClassSpec::mBaseClassFactory offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CScrLuaBaseClassSpec) == 0x1C, "CScrLuaBaseClassSpec size must be 0x1C");
} // namespace moho
