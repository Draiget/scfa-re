// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "legacy/containers/String.h"
#include "legacy/containers/Vector.h"
#include "moho/render/IDecalGroup.h"

namespace scfa
{
  class BinaryReader;
  class BinaryWriter;
} // namespace scfa

namespace moho
{
  class CDecalGroup final : public IDecalGroup
  {
  public:
    /**
     * Initializes one decal-group object with the provided group index, empty
     * display name string, and empty decal-index vector lanes.
     */
    explicit CDecalGroup(std::int32_t index);

    /**
     * Releases owned decal-index storage and heap-backed name storage, then
     * resets the object into base `IDecalGroup` empty state lanes.
     */
    ~CDecalGroup() override;

    /**
     * Returns the address of the stored group index lane.
     */
    [[nodiscard]] std::int32_t* GetIndex() override;

    /**
     * Returns mutable access to the group display-name string lane.
     */
    [[nodiscard]] fa::string* GetName() override;

    /**
     * Duplicate vtable lane for mutable group display-name string access.
     */
    [[nodiscard]] fa::string* GetNameAlias() override;

    /**
     * Returns mutable access to the tracked decal-index vector lane.
     */
    [[nodiscard]] fa::vector<std::int32_t>* GetDecals() override;

    /**
     * Duplicate vtable lane for mutable tracked decal-index vector access.
     */
    [[nodiscard]] fa::vector<std::int32_t>* GetDecalsAlias() override;

    /**
     * Reads `decal->mIndex` and tail-calls the index-taking overload through
     * this same vtable. No null check on `decal`.
     */
    [[nodiscard]] bool Contains(CWldTerrainDecal* decal) override;

    /**
     * Linear scan of `mDecals` for `decalIndex`, returning whether the scan
     * stopped before the end.
     */
    [[nodiscard]] bool Contains(std::int32_t decalIndex) override;

    /**
     * Reads `decal->mIndex` and tail-calls the index-taking overload through
     * this same vtable. No null check on `decal`.
     */
    void Add(CWldTerrainDecal* decal) override;

    /**
     * Appends `decalIndex` to `mDecals` unless the group already tracks it.
     * The membership test is a virtual call to slot 7, not an inlined scan.
     */
    void Add(std::int32_t decalIndex) override;

    /**
     * Reads `decal->mIndex` and tail-calls the index-taking overload through
     * this same vtable. No null check on `decal`.
     */
    void RemoveFromGroup(CWldTerrainDecal* decal) override;

    /**
     * Removes one matching decal-index lane from `mDecals` and compacts the
     * trailing entries.
     */
    void RemoveFromGroup(std::int32_t decalIndex) override;

    void WriteToStream(scfa::BinaryWriter& writer) override;

    /**
     * Inverse of `WriteToStream`: clears the decal-index lane, then reads the group index, name, decal count. The
     * trailing `version` argument is passed through by the load stream but unused here.
     */
    void ReadFromStream(scfa::BinaryReader& reader, int version) override;

  public:
    std::int32_t mIndex = 0;            // +0x04
    fa::string mName{};                 // +0x08
    fa::vector<std::int32_t> mDecals{}; // +0x24
  };

  SCFA_LAYOUT_ASSERT(offsetof(CDecalGroup, mIndex) == 0x04, "CDecalGroup::mIndex offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(CDecalGroup, mName) == 0x08, "CDecalGroup::mName offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(CDecalGroup, mDecals) == 0x24, "CDecalGroup::mDecals offset must be 0x24");
  SCFA_LAYOUT_ASSERT(sizeof(CDecalGroup) == 0x34, "CDecalGroup size must be 0x34");
} // namespace moho
