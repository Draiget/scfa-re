// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "legacy/containers/String.h"
#include "moho/sim/CSimConCommand.h"
#include "moho/sim/CSimConVarInstanceBase.h"

namespace moho
{
  class Sim;
  class CSimConVarInstanceBase;

  class CSimConVarBase : public CSimConCommand
  {
  public:
    /**
     * Initializes one convar definition lane, assigns a unique global convar
     * index.
     */
    CSimConVarBase(bool allowWithoutCheats, const char* name);

    /**
     * Resolves the per-Sim convar instance and forwards command args to instance handler slot.
     */
    int
    Run(Sim* sim, ParsedCommandArgs* commandArgs, moho::math::Vector3f*, CArmyImpl*, EntitySetTemplate<Unit>*) override;

    /**
     * Identity virtual used by base vtable; returns `this`.
     */
    CSimConVarBase* Identity() override;

    /**
     * Allocates and initializes a typed `CSimConVarInstanceBase` for this convar definition.
     */
    virtual CSimConVarInstanceBase* CreateInstance() = 0; // slot 2

    [[nodiscard]] static std::uint32_t AllocateSimConVarIndex() noexcept;

  public:
    std::uint32_t mIndex; // +0x0C
  };

  /**
   * Returns the current process-global sim-convar index counter (number of distinct console variables registered so
   * far). Used by the Sim load- serializer to grow `mSimVars` to full convar count before indexing.
   */
  [[nodiscard]] std::uint32_t GetSimConVarIndexCounter() noexcept;

  SCFA_LAYOUT_ASSERT(sizeof(CSimConVarBase) == 0x10, "CSimConVarBase size must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(CSimConVarBase, mName) == 0x04, "CSimConVarBase::mName offset must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(CSimConVarBase, mAllowWithoutCheats) == 0x08,
    "CSimConVarBase::mAllowWithoutCheats offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CSimConVarBase, mIndex) == 0x0C, "CSimConVarBase::mIndex offset must be 0x0C");

  template <typename T>
  class TSimConVar : public CSimConVarBase
  {
  public:
    TSimConVar(
      bool allowWithoutCheats,
      const char* name,
      const T& defaultValue
    )
      : CSimConVarBase(allowWithoutCheats, name)
      , mDefaultValue(defaultValue)
    {}

    /**
     * not explicitly specialized like `<bool>`/`<float>` below, so this generic body is what the compiler actually
     * emits for `int`. `T = fa::string` does NOT use this generic body.
     */
    CSimConVarInstanceBase* CreateInstance() override
    {
      auto* const instance = new TSimConVarInstance<T>();
      if (!instance) {
        return nullptr;
      }

      instance->mName = mName;
      instance->mValue = mDefaultValue;
      return instance;
    }

  public:
    T mDefaultValue; // 0x10
  };

  /**
   * Allocates one bool convar-instance object and seeds its name/default value.
   */
  template <>
  CSimConVarInstanceBase* TSimConVar<bool>::CreateInstance();

  /**
   * Initializes one bool convar definition, assigning convar index and default
   * bool payload lane.
   */
  template <>
  TSimConVar<bool>::TSimConVar(bool allowWithoutCheats, const char* name, const bool& defaultValue);

  /**
   * Allocates one float convar-instance object and seeds its name/default value.
   */
  template <>
  CSimConVarInstanceBase* TSimConVar<float>::CreateInstance();

  /**
   * Allocates one string sim-convar instance and constructs it in place from this convar's name and a copy of its
   * default value.
   */
  template <>
  CSimConVarInstanceBase* TSimConVar<fa::string>::CreateInstance();

  SCFA_LAYOUT_ASSERT(
    offsetof(TSimConVar<bool>, mDefaultValue) == 0x10,
    "TSimConVar<bool>::mDefaultValue offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(TSimConVar<int>, mDefaultValue) == 0x10,
    "TSimConVar<int>::mDefaultValue offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(TSimConVar<float>, mDefaultValue) == 0x10,
    "TSimConVar<float>::mDefaultValue offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(TSimConVar<std::uint8_t>, mDefaultValue) == 0x10,
    "TSimConVar<uint8_t>::mDefaultValue offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(TSimConVar<fa::string>, mDefaultValue) == 0x10,
    "TSimConVar<string>::mDefaultValue offset must be 0x10"
  );
} // namespace moho
