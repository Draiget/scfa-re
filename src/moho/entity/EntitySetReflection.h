// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "scfa/core/reflection/Reflection.h"

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
  struct SerHelperBase;
} // namespace scfa

namespace moho
{
  class EntitySetBaseTypeInfo final : public scfa::RType
  {
  public:
    /**
     * Constructs/preregisters RTTI metadata for `EntitySetBase`.
     */
    EntitySetBaseTypeInfo();

    /**
     * Releases reflected base/field vectors for `EntitySetBaseTypeInfo`.
     */
    ~EntitySetBaseTypeInfo() override;

    /**
     * Returns `"EntitySetBase"` as the reflection type-name.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Sets size/version metadata and finalizes type setup.
     */
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(EntitySetBaseTypeInfo) == 0x64, "EntitySetBaseTypeInfo size must be 0x64");

  class EntitySetTypeInfo final : public scfa::RType
  {
  public:
    /**
     * Constructs/preregisters RTTI metadata for `EntitySetTemplate<Entity>`.
     */
    EntitySetTypeInfo();

    /**
     * Releases reflected base/field vectors for `EntitySetTypeInfo`.
     */
    ~EntitySetTypeInfo() override;

    /**
     * Returns `"EntitySet"` as the reflection type-name.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Sets size/version metadata, adds `EntitySetBase` as base, and finalizes type setup.
     */
    void Init() override;

  private:
    static void AddBase_EntitySetBaseVariant1(scfa::RType* typeInfo);
    friend void add_EntitySetBaseBase(scfa::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(EntitySetTypeInfo) == 0x64, "EntitySetTypeInfo size must be 0x64");

  class WeakEntitySetTypeInfo final : public scfa::RType
  {
  public:
    /**
     * Constructs/preregisters RTTI metadata for `WeakEntitySetTemplate<Entity>`.
     */
    WeakEntitySetTypeInfo();

    /**
     * Releases reflected base/field vectors for `WeakEntitySetTypeInfo`.
     */
    ~WeakEntitySetTypeInfo() override;

    /**
     * Returns `"WeakEntitySet"` as the reflection type-name.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Sets size/version metadata, adds `EntitySetTemplate<Entity>` as base, and finalizes type setup.
     */
    void Init() override;

  private:
    static void AddBase_EntitySet(scfa::RType* typeInfo);
    friend void add_EntitySetBaseWeakBase(scfa::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(WeakEntitySetTypeInfo) == 0x64, "WeakEntitySetTypeInfo size must be 0x64");

  /**
   * Constructs global `EntitySetBaseTypeInfo` and registers process-exit cleanup.
   */
  void register_EntitySetBaseTypeInfo();

  /**
   * Constructs global `EntitySetTypeInfo` and registers process-exit cleanup.
   */
  void register_EntitySetTypeInfo();

  /**
   * Constructs global `WeakEntitySetTypeInfo` and registers process-exit cleanup.
   */
  void register_WeakEntitySetTypeInfo();
} // namespace moho
