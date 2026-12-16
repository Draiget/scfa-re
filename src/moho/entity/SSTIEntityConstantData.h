// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

namespace scfa
{
  class RType;
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  struct REntityBlueprint;

  struct SSTIEntityConstantData
  {
    /**
     * Deserializes entity id, unowned entity-blueprint pointer, and creation tick.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Serializes entity id, unowned entity-blueprint pointer, and creation tick.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    std::int32_t mEntityId;       // +0x00
    REntityBlueprint* mBlueprint; // +0x04
    std::uint32_t mTickCreated;   // +0x08
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityConstantData, mEntityId) == 0x00,
    "SSTIEntityConstantData::mEntityId offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityConstantData, mBlueprint) == 0x04,
    "SSTIEntityConstantData::mBlueprint offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityConstantData, mTickCreated) == 0x08,
    "SSTIEntityConstantData::mTickCreated offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SSTIEntityConstantData) == 0x0C, "SSTIEntityConstantData size must be 0x0C");

  /**
   * Constructs/preregisters RTTI metadata for `SSTIEntityConstantData`.
   */
  [[nodiscard]] scfa::RType* preregister_SSTIEntityConstantDataTypeInfo();
} // namespace moho
