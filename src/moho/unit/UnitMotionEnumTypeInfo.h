// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "scfa/core/reflection/Reflection.h"
#include "moho/unit/EUnitMotionEnums.h"

namespace moho
{
  /**
   * Reflection descriptor for `EUnitMotionState`.
   */
  class EUnitMotionStateTypeInfo final : public scfa::REnumType
  {
  public:
    ~EUnitMotionStateTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };
  SCFA_LAYOUT_ASSERT(sizeof(EUnitMotionStateTypeInfo) == 0x78, "EUnitMotionStateTypeInfo size must be 0x78");

  /**
   * Reflection descriptor for `EUnitMotionCarrierEvent`.
   */
  class EUnitMotionCarrierEventTypeInfo final : public scfa::REnumType
  {
  public:
    ~EUnitMotionCarrierEventTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };
  SCFA_LAYOUT_ASSERT(
    sizeof(EUnitMotionCarrierEventTypeInfo) == 0x78,
    "EUnitMotionCarrierEventTypeInfo size must be 0x78"
  );

  /**
   * Reflection descriptor for `EUnitMotionHorzEvent`.
   */
  class EUnitMotionHorzEventTypeInfo final : public scfa::REnumType
  {
  public:
    ~EUnitMotionHorzEventTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };
  SCFA_LAYOUT_ASSERT(sizeof(EUnitMotionHorzEventTypeInfo) == 0x78, "EUnitMotionHorzEventTypeInfo size must be 0x78");

  /**
   * Reflection descriptor for `EUnitMotionVertEvent`.
   */
  class EUnitMotionVertEventTypeInfo final : public scfa::REnumType
  {
  public:
    ~EUnitMotionVertEventTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };
  SCFA_LAYOUT_ASSERT(sizeof(EUnitMotionVertEventTypeInfo) == 0x78, "EUnitMotionVertEventTypeInfo size must be 0x78");

  /**
   * Reflection descriptor for `EUnitMotionTurnEvent`.
   */
  class EUnitMotionTurnEventTypeInfo final : public scfa::REnumType
  {
  public:
    ~EUnitMotionTurnEventTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };
  SCFA_LAYOUT_ASSERT(sizeof(EUnitMotionTurnEventTypeInfo) == 0x78, "EUnitMotionTurnEventTypeInfo size must be 0x78");

  /**
   * Constructs/preregisters the reflected enum descriptor for
   * `EUnitMotionState`.
   */
  scfa::REnumType* construct_EUnitMotionStateTypeInfo();

  /**
   * Constructs/preregisters the reflected enum descriptor for
   * `EUnitMotionCarrierEvent`.
   */
  scfa::REnumType* construct_EUnitMotionCarrierEventTypeInfo();

  /**
   * Constructs/preregisters the reflected enum descriptor for
   * `EUnitMotionHorzEvent`.
   */
  scfa::REnumType* construct_EUnitMotionHorzEventTypeInfo();

  /**
   * Constructs/preregisters the reflected enum descriptor for
   * `EUnitMotionVertEvent`.
   */
  scfa::REnumType* construct_EUnitMotionVertEventTypeInfo();

  /**
   * Constructs/preregisters the reflected enum descriptor for
   * `EUnitMotionTurnEvent`.
   */
  scfa::REnumType* construct_EUnitMotionTurnEventTypeInfo();

  void register_EUnitMotionStateTypeInfo();

  int register_EUnitMotionStatePrimitiveSerializer();

  void register_EUnitMotionCarrierEventTypeInfo();

  int register_EUnitMotionCarrierEventPrimitiveSerializer();

  void register_EUnitMotionHorzEventTypeInfo();

  int register_EUnitMotionHorzEventPrimitiveSerializer();

  void register_EUnitMotionVertEventTypeInfo();

  int register_EUnitMotionVertEventPrimitiveSerializer();

  void register_EUnitMotionTurnEventTypeInfo();

  int register_EUnitMotionTurnEventPrimitiveSerializer();
} // namespace moho
