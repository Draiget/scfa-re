// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include "../../legacy/containers/String.h"
#include "scfa/core/reflection/Reflection.h"

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class CIntelGrid;

  /**
   * Constant/identity payload for army sync state (the first 0x80 bytes of the IArmy subobject).
   */
  struct SSTIArmyConstantData
  {
    static scfa::RType* sType;

    /**
     * Initializes fixed army identity lanes, zeroes civilian state, and clears
     * all tracked intel-grid shared-pointer lanes.
     */
    SSTIArmyConstantData();

    /**
     * Clones fixed identity/string lanes and all eight tracked shared
     * `CIntelGrid` pointer lanes from one source payload.
     */
    SSTIArmyConstantData(const SSTIArmyConstantData& other);

    /**
     * Releases shared intel-grid lanes and tears down owned name strings in
     * reverse member order.
     */
    ~SSTIArmyConstantData();

    /**
     * Serializes fixed army identity lanes and all eight tracked shared
     * `CIntelGrid` pointer lanes to a write archive.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Reads `mArmyIndex` (uint), `mArmyName`, `mPlayerName`, `mIsCivilian`, then eight tracked-shared `CIntelGrid`
     * pointers from a read archive in field-declaration order.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    std::int32_t mArmyIndex;                        // +0x00
    fa::string mArmyName;                           // +0x04
    fa::string mPlayerName;                         // +0x20
    std::uint8_t mIsCivilian;                       // +0x3C
    std::uint8_t mPad3D[3];                         // +0x3D
    std::shared_ptr<CIntelGrid> mVisionReconGrid;   // +0x40
    std::shared_ptr<CIntelGrid> mWaterReconGrid;    // +0x48
    std::shared_ptr<CIntelGrid> mRadarReconGrid;    // +0x50
    std::shared_ptr<CIntelGrid> mSonarReconGrid;    // +0x58
    std::shared_ptr<CIntelGrid> mOmniReconGrid;     // +0x60
    std::shared_ptr<CIntelGrid> mRciReconGrid;      // +0x68
    std::shared_ptr<CIntelGrid> mSciReconGrid;      // +0x70
    std::shared_ptr<CIntelGrid> mVciReconGrid;      // +0x78
  };

  /**
   * Assigns one `SSTIArmyConstantData` payload from `source` into `destination` and returns the destination pointer.
   * `UserArmy`'s constructor uses this to stamp the sim-supplied constant data over its payload base.
   */
  SSTIArmyConstantData* AssignArmyConstantData(const SSTIArmyConstantData& source, SSTIArmyConstantData* destination);

  SCFA_LAYOUT_ASSERT(sizeof(std::shared_ptr<CIntelGrid>) == 0x08, "shared_ptr<CIntelGrid> size must be 0x08");
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyConstantData, mArmyName) == 0x04,
    "SSTIArmyConstantData::mArmyName offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyConstantData, mPlayerName) == 0x20,
    "SSTIArmyConstantData::mPlayerName offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyConstantData, mIsCivilian) == 0x3C,
    "SSTIArmyConstantData::mIsCivilian offset must be 0x3C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyConstantData, mVisionReconGrid) == 0x40,
    "SSTIArmyConstantData::mVisionReconGrid offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIArmyConstantData, mVciReconGrid) == 0x78,
    "SSTIArmyConstantData::mVciReconGrid offset must be 0x78"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SSTIArmyConstantData) == 0x80, "SSTIArmyConstantData size must be 0x80");

  /**
   * Reflection serializer for the distinct `EntId` descriptor.
   */
  class EntIdSerializer : public scfa::SerHelperBase
  {
  public:
    /**
     * Default-constructs the `scfa::SerHelperBase` base and binds the
     * load/save callback fields.
     */
    EntIdSerializer();

    /**
     * Unlinks this helper node from whatever intrusive list it currently
     * sits in and restores a self-linked sentinel state.
     */
    ~EntIdSerializer();

    /**
     * Reads the raw `EntId` value directly through the archive.
     */
    static void Deserialize(scfa::ReadArchive* archive, void* objectPtr, int version, scfa::RRef* ownerRef);

    /**
     * Writes the raw `EntId` value directly through the archive.
     */
    static void Serialize(scfa::WriteArchive* archive, void* objectPtr, int version, scfa::RRef* ownerRef);

    /**
     * Binds load/save serializer callbacks into the original distinct class RTTI, represented by EntIdValue while
     * engine callsites use integer aliases. The per-type cache must not resolve int's descriptor.
     */
    void Init() override;

  public:
    scfa::RType::load_func_t mLoadCallback; // +0x0C
    scfa::RType::save_func_t mSaveCallback; // +0x10
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(EntIdSerializer, mLoadCallback) == 0x0C,
    "EntIdSerializer::mLoadCallback offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(EntIdSerializer, mSaveCallback) == 0x10,
    "EntIdSerializer::mSaveCallback offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(sizeof(EntIdSerializer) == 0x14, "EntIdSerializer size must be 0x14");
} // namespace moho
