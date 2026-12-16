// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once
#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/Rect2.h"
#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  class CGeomSolid3;
  class CHeightField;

  enum EDepositType : std::int32_t
  {
    kNone = 0x0,
    kMass = 0x1,
    kHydrocarbon = 0x2,
  };

  struct ResourceDeposit
  {
    // `ResourceDeposit`, lazily resolved and written by
    // `ResourceDepositSerializer::Init()` (ResourceDeposit.cpp).
    // Confirmed via raw asm: that Init() body reads/writes this static
    // directly (`Moho__ResourceDeposit__sType`), matching the same
    // `T::sType` caching shape used by `SPointVector::sType`/`CAniPose::
    // sType`/`BVIntSet::sType`.
    static scfa::RType* sType;

    scfa::Rect2i footprintRect; // +0x00

    EDepositType depositType; // +0x10

    /**
     * Loads the footprint rectangle and deposit resource type from a reflected
     * archive stream into one `ResourceDeposit` payload.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Writes one reflected `ResourceDeposit` payload into an archive by serializing the footprint rectangle first and
     * the resource-type lane second.
     */
    void MemberSerialize(scfa::WriteArchive* archive);

    /**
     * Builds a terrain-aligned AABB for the deposit corners and tests it against
     * the provided clipping solid.
     */
    [[nodiscard]] bool Intersects(const CGeomSolid3& solid, const CHeightField& field) const;
  };

  /**
   * Patch-parity payload for `GetDepositsAroundPoint` style queries.
   *
   * Carries the original deposit record plus center-distance from the query
   * point in world/grid XZ space.
   */
  struct ResourceDepositDistance
  {
    ResourceDeposit deposit; // +0x00
    float centerDistance;    // +0x14
  };

  class ResourceDepositTypeInfo : public scfa::RType
  {
  public:
    /**
     * Initializes base reflection lanes and preregisters RTTI ownership for
     * `ResourceDeposit`.
     */
    ResourceDepositTypeInfo();

    ~ResourceDepositTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    /**
     * Sets reflected object size for `ResourceDeposit` and finalizes type
     * registration metadata.
     */
    void Init() override;
  };

  /**
   * Constructs startup-owned `ResourceDepositTypeInfo` storage and registers
   * process-exit teardown.
   */
  void register_ResourceDepositTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(ResourceDeposit) == 0x14, "ResourceDeposit size must be 0x14");
  SCFA_LAYOUT_ASSERT(
    offsetof(ResourceDeposit, depositType) == 0x10,
    "ResourceDeposit::depositType offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(sizeof(ResourceDepositDistance) == 0x18, "ResourceDepositDistance size must be 0x18");
  SCFA_LAYOUT_ASSERT(
    offsetof(ResourceDepositDistance, centerDistance) == 0x14,
    "ResourceDepositDistance::centerDistance offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(sizeof(ResourceDepositTypeInfo) == 0x64, "ResourceDepositTypeInfo size must be 0x64");
} // namespace moho
