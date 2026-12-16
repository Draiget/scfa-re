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
    fa::vector<SOCellPos> mCells;
    const SFootprint* mFootprint = nullptr;
  };

  /**
   * Network/sync variable payload for per-army runtime state.
   * Field coverage follows FA + Moho serializer/copy evidence; unresolved sub-ranges
   * remain explicit offset-scoped runtime blocks.
   */
  struct SSTIArmyVariableData
  {
    static scfa::RType* sType;

    SCFA_PACKED_PLACE(SEconTotals mEconomyTotals);
    SCFA_PACKED_PLACE(BVIntSet mNeutrals);
    SCFA_PACKED_PLACE(BVIntSet mAllies);
    SCFA_PACKED_PLACE(BVIntSet mEnemies);
    SCFA_PACKED_PLACE(std::uint8_t mIsAlly);
    SCFA_PACKED_PLACE(std::uint8_t mPad_00A1_00A8[0x07]{});
    SCFA_PACKED_PLACE(BVIntSet mValidCommandSources);
    SCFA_PACKED_PLACE(std::uint32_t mPlayerColorBgra);
    SCFA_PACKED_PLACE(std::uint32_t mArmyColorBgra);
    SCFA_PACKED_PLACE(fa::string mArmyType);
    SCFA_PACKED_PLACE(std::int32_t mFaction);
    SCFA_PACKED_PLACE(std::uint8_t mUseWholeMap);
    SCFA_PACKED_PLACE(std::uint8_t mPad_00F1_00F4[0x03]{});
    SCFA_PACKED_PLACE(SArmyPathPreview mPathPreview);
    SCFA_PACKED_PLACE(std::uint8_t mShowScore);
    SCFA_PACKED_PLACE(std::uint8_t mRuntimePad_0109_0110[0x07]{});
    SCFA_PACKED_PLACE(EntityCategorySet mCategoryFilterSet);
    SCFA_PACKED_PLACE(std::uint8_t mIsOutOfGame);
    SCFA_PACKED_PLACE(std::uint8_t mPad_0139_013C[0x03]{});
    SCFA_PACKED_PLACE(moho::math::Vector2f mArmyStart);
    SCFA_PACKED_PLACE(std::int32_t mNoRushTimer);
    SCFA_PACKED_PLACE(float mNoRushRadius);
    SCFA_PACKED_PLACE(moho::math::Vector2f mNoRushOffset);
    SCFA_PACKED_PLACE(float mHandicapValue);
    SCFA_PACKED_PLACE(float mHandicapExtra);
    SCFA_PACKED_PLACE(std::uint8_t mPad_015C_0160[0x04]{});
    SCFA_RETAIL_PLACE(SEconTotals mEconomyTotals);
    std::uint8_t mIsResourceSharingEnabled;
    std::uint8_t mPad_0039_0040[0x07]{};
    SCFA_RETAIL_PLACE(BVIntSet mNeutrals);
    SCFA_RETAIL_PLACE(BVIntSet mAllies);
    SCFA_RETAIL_PLACE(BVIntSet mEnemies);
    SCFA_RETAIL_PLACE(std::uint8_t mIsAlly);
    SCFA_RETAIL_PLACE(std::uint8_t mPad_00A1_00A8[0x07]{});
    SCFA_RETAIL_PLACE(BVIntSet mValidCommandSources);
    SCFA_RETAIL_PLACE(std::uint32_t mPlayerColorBgra);
    SCFA_RETAIL_PLACE(std::uint32_t mArmyColorBgra);
    SCFA_RETAIL_PLACE(fa::string mArmyType);
    SCFA_RETAIL_PLACE(std::int32_t mFaction);
    SCFA_RETAIL_PLACE(std::uint8_t mUseWholeMap);
    SCFA_RETAIL_PLACE(std::uint8_t mPad_00F1_00F4[0x03]{});
    SCFA_RETAIL_PLACE(SArmyPathPreview mPathPreview);
    SCFA_RETAIL_PLACE(std::uint8_t mShowScore);
    SCFA_RETAIL_PLACE(std::uint8_t mRuntimePad_0109_0110[0x07]{});
    SCFA_RETAIL_PLACE(EntityCategorySet mCategoryFilterSet);
    SCFA_RETAIL_PLACE(std::uint8_t mIsOutOfGame);
    SCFA_RETAIL_PLACE(std::uint8_t mPad_0139_013C[0x03]{});
    SCFA_RETAIL_PLACE(moho::math::Vector2f mArmyStart);
    SCFA_RETAIL_PLACE(std::int32_t mNoRushTimer);
    SCFA_RETAIL_PLACE(float mNoRushRadius);
    SCFA_RETAIL_PLACE(moho::math::Vector2f mNoRushOffset);
    SCFA_RETAIL_PLACE(float mHandicapValue);
    SCFA_RETAIL_PLACE(float mHandicapExtra);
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

  /**
   * Assigns one `SSTIArmyVariableData` payload from `source` into
   * `destination` and returns the destination pointer.
   */
  SSTIArmyVariableData* AssignArmyVariableData(const SSTIArmyVariableData& source, SSTIArmyVariableData* destination);
} // namespace moho
