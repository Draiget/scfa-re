// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "moho/containers/BVIntSet.h"
#include "scfa/core/reflection/Reflection.h"
#include "legacy/containers/String.h"
#include "legacy/containers/Vector.h"
#include "moho/entity/EntityCategoryLookupResolver.h"
#include "moho/sim/CSimArmyEconomyInfo.h"
#include "moho/sim/SOCellPos.h"
#include "moho/math/Vector2.h"

namespace moho
{
  struct SFootprint;

  /**
   * The path preview the sim publishes to an army
   * (`CArmyImpl::SetPathPreview`): the cells of the last accepted preview path
   * and the footprint it was searched with, which the UI draws
   * (`DrawPathPreview`).
   */
  struct SArmyPathPreview
  {
    fa::vector<SOCellPos> mCells;           // +0x00
    const SFootprint* mFootprint = nullptr; // +0x10
  };

  SCFA_LAYOUT_ASSERT(offsetof(SArmyPathPreview, mCells) == 0x00, "SArmyPathPreview::mCells offset must be 0x00");
  SCFA_LAYOUT_ASSERT(
    offsetof(SArmyPathPreview, mFootprint) == 0x10,
    "SArmyPathPreview::mFootprint offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SArmyPathPreview) == 0x14, "SArmyPathPreview size must be 0x14");

  /**
   * Network/sync variable payload for per-army runtime state.
   * Field coverage follows FA + Moho serializer/copy evidence; unresolved sub-ranges
   * remain explicit offset-scoped runtime blocks.
   */
  struct SSTIArmyVariableData
  {
    static scfa::RType* sType;

    SCFA_PACKED_PLACE(SEconTotals mEconomyTotals); // 0x000
    SCFA_PACKED_PLACE(BVIntSet mNeutrals);         // 0x040
    SCFA_PACKED_PLACE(BVIntSet mAllies);           // 0x060
    SCFA_PACKED_PLACE(BVIntSet mEnemies);          // 0x080
    SCFA_PACKED_PLACE(std::uint8_t mIsAlly);       // 0x0A0
    SCFA_PACKED_PLACE(std::uint8_t mPad_00A1_00A8[0x07]{});
    SCFA_PACKED_PLACE(BVIntSet mValidCommandSources);  // 0x0A8
    SCFA_PACKED_PLACE(std::uint32_t mPlayerColorBgra); // 0x0C8
    SCFA_PACKED_PLACE(std::uint32_t mArmyColorBgra);   // 0x0CC
    SCFA_PACKED_PLACE(fa::string mArmyType);           // 0x0D0
    SCFA_PACKED_PLACE(std::int32_t mFaction);          // 0x0EC
    SCFA_PACKED_PLACE(std::uint8_t mUseWholeMap);      // 0x0F0
    SCFA_PACKED_PLACE(std::uint8_t mPad_00F1_00F4[0x03]{});
    SCFA_PACKED_PLACE(SArmyPathPreview mPathPreview); // 0x0F4
    SCFA_PACKED_PLACE(std::uint8_t mShowScore);       // 0x108
    SCFA_PACKED_PLACE(std::uint8_t mRuntimePad_0109_0110[0x07]{});
    SCFA_PACKED_PLACE(EntityCategorySet mCategoryFilterSet); // 0x110
    SCFA_PACKED_PLACE(std::uint8_t mIsOutOfGame);            // 0x138
    SCFA_PACKED_PLACE(std::uint8_t mPad_0139_013C[0x03]{});
    SCFA_PACKED_PLACE(moho::math::Vector2f mArmyStart); // 0x13C
    SCFA_PACKED_PLACE(std::int32_t mNoRushTimer);   // 0x144
    SCFA_PACKED_PLACE(float mNoRushRadius);         // 0x148
    SCFA_PACKED_PLACE(moho::math::Vector2f mNoRushOffset); // 0x14C
    SCFA_PACKED_PLACE(float mHandicapValue);        // 0x154
    SCFA_PACKED_PLACE(float mHandicapExtra);        // 0x158
    SCFA_PACKED_PLACE(std::uint8_t mPad_015C_0160[0x04]{});
    SCFA_RETAIL_PLACE(SEconTotals mEconomyTotals); // 0x000
    std::uint8_t mIsResourceSharingEnabled; // 0x038
    std::uint8_t mPad_0039_0040[0x07]{};
    SCFA_RETAIL_PLACE(BVIntSet mNeutrals);   // 0x040
    SCFA_RETAIL_PLACE(BVIntSet mAllies);     // 0x060
    SCFA_RETAIL_PLACE(BVIntSet mEnemies);    // 0x080
    SCFA_RETAIL_PLACE(std::uint8_t mIsAlly); // 0x0A0
    SCFA_RETAIL_PLACE(std::uint8_t mPad_00A1_00A8[0x07]{});
    SCFA_RETAIL_PLACE(BVIntSet mValidCommandSources);  // 0x0A8
    SCFA_RETAIL_PLACE(std::uint32_t mPlayerColorBgra); // 0x0C8
    SCFA_RETAIL_PLACE(std::uint32_t mArmyColorBgra);   // 0x0CC
    SCFA_RETAIL_PLACE(fa::string mArmyType);           // 0x0D0
    SCFA_RETAIL_PLACE(std::int32_t mFaction);          // 0x0EC
    SCFA_RETAIL_PLACE(std::uint8_t mUseWholeMap);      // 0x0F0
    SCFA_RETAIL_PLACE(std::uint8_t mPad_00F1_00F4[0x03]{});
    SCFA_RETAIL_PLACE(SArmyPathPreview mPathPreview); // 0x0F4
    SCFA_RETAIL_PLACE(std::uint8_t mShowScore);       // 0x108
    SCFA_RETAIL_PLACE(std::uint8_t mRuntimePad_0109_0110[0x07]{});
    SCFA_RETAIL_PLACE(EntityCategorySet mCategoryFilterSet); // 0x110
    SCFA_RETAIL_PLACE(std::uint8_t mIsOutOfGame);            // 0x138
    SCFA_RETAIL_PLACE(std::uint8_t mPad_0139_013C[0x03]{});
    SCFA_RETAIL_PLACE(moho::math::Vector2f mArmyStart); // 0x13C
    SCFA_RETAIL_PLACE(std::int32_t mNoRushTimer);   // 0x144
    SCFA_RETAIL_PLACE(float mNoRushRadius);         // 0x148
    SCFA_RETAIL_PLACE(moho::math::Vector2f mNoRushOffset); // 0x14C
    SCFA_RETAIL_PLACE(float mHandicapValue);        // 0x154
    SCFA_RETAIL_PLACE(float mHandicapExtra);        // 0x158
    SCFA_RETAIL_PLACE(std::uint8_t mPad_015C_0160[0x04]{});

    /**
     * Initializes army variable payload defaults (economy zeros, "None" army
     * type, no-rush defaults, enabled ally/show-score lanes).
     */
    SSTIArmyVariableData();

    /**
     * Clones army-variable runtime payload lanes, including Set/category
     * bitfields and legacy vector/string members, from one source object.
     */
    SSTIArmyVariableData(const SSTIArmyVariableData& other);

    /**
     * Tears down set/vector/string member lanes for one army-variable payload.
     */
    ~SSTIArmyVariableData();

    /**
     * Reads the serialized army-variable payload from `archive`.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Writes the serialized army-variable payload to `archive`.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mEconomyTotals) == 0x000,
    "SSTIArmyVariableData::mEconomyTotals offset must be 0x000"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mNeutrals) == 0x040,
    "SSTIArmyVariableData::mNeutrals offset must be 0x040"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mAllies) == 0x060,
    "SSTIArmyVariableData::mAllies offset must be 0x060"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mEnemies) == 0x080,
    "SSTIArmyVariableData::mEnemies offset must be 0x080"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mValidCommandSources) == 0x0A8,
    "SSTIArmyVariableData::mValidCommandSources offset must be 0x0A8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mArmyType) == 0x0D0,
    "SSTIArmyVariableData::mArmyType offset must be 0x0D0"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mUseWholeMap) == 0x0F0,
    "SSTIArmyVariableData::mUseWholeMap offset must be 0x0F0"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mPathPreview) == 0x0F4,
    "SSTIArmyVariableData::mPathPreview offset must be 0x0F4"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mShowScore) == 0x108,
    "SSTIArmyVariableData::mShowScore offset must be 0x108"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mCategoryFilterSet) == 0x110,
    "SSTIArmyVariableData::mCategoryFilterSet offset must be 0x110"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mIsOutOfGame) == 0x138,
    "SSTIArmyVariableData::mIsOutOfGame offset must be 0x138"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mArmyStart) == 0x13C,
    "SSTIArmyVariableData::mArmyStart offset must be 0x13C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mNoRushTimer) == 0x144,
    "SSTIArmyVariableData::mNoRushTimer offset must be 0x144"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mNoRushRadius) == 0x148,
    "SSTIArmyVariableData::mNoRushRadius offset must be 0x148"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mNoRushOffset) == 0x14C,
    "SSTIArmyVariableData::mNoRushOffset offset must be 0x14C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mHandicapValue) == 0x154,
    "SSTIArmyVariableData::mHandicapValue offset must be 0x154"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyVariableData, mHandicapExtra) == 0x158,
    "SSTIArmyVariableData::mHandicapExtra offset must be 0x158"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SSTIArmyVariableData) == 0x160, "SSTIArmyVariableData size must be 0x160");

  class SSTIArmyVariableDataTypeInfo : public scfa::RType
  {
  public:
    /**
     * Initializes base reflection state and preregisters RTTI ownership for
     * `SSTIArmyVariableData`.
     */
    SSTIArmyVariableDataTypeInfo();

    /**
     * Scalar deleting destructor thunk body for type descriptor.
     */
    ~SSTIArmyVariableDataTypeInfo() override;

    /**
     * Returns RTTI registration name literal for this payload type.
     */
    [[nodiscard]]
    const char* GetName() const override;

    /**
     * Publishes payload size and finalizes base RType initialization.
     */
    void Init() override;
  };

  /**
   * Constructs the startup `SSTIArmyVariableDataTypeInfo` object.
   */
  void register_SSTIArmyVariableDataTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(SSTIArmyVariableDataTypeInfo) == 0x64, "SSTIArmyVariableDataTypeInfo size must be 0x64");

  /**
   * Assigns one `SSTIArmyVariableData` payload from `source` into
   * `destination` and returns the destination pointer.
   */
  SSTIArmyVariableData* AssignArmyVariableData(const SSTIArmyVariableData& source, SSTIArmyVariableData* destination);
} // namespace moho
