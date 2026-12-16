// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "CIntelPosHandle.h"

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace scfa
{
  class ReadArchive;
  class RRef;
  class SerConstructResult;
} // namespace scfa

namespace moho
{
  class CAiReconDBImpl;
  class IAiReconDB;
  class Sim;

  enum EIntelCounter : std::int32_t
  {
    INTELCOUNTER_None = 0x00,
    INTELCOUNTER_RadarStealthField = 0x01,
    INTELCOUNTER_SonarStealthField = 0x02,
    INTELCOUNTER_CloakField = 0x08,
  };

  /**
   * counter-intel handle used for radar/sonar stealth and cloak fields.
   */
  class CIntelCounterHandle : public CIntelPosHandle
  {
  public:
    [[nodiscard]] static scfa::RType* StaticGetClass();

    static scfa::RType* sType;

    /**
     * Initializes counter-intel handle state, owner pointers, and type selector.
     */
    CIntelCounterHandle(std::uint32_t radius, Sim* sim, EIntelCounter type, CAiReconDBImpl* reconDB);

    /**
     * Removes currently applied counter-intel coverage and then tears down base
     * intel-handle ownership.
     */
    ~CIntelCounterHandle();

    /**
     * Builds a new `CIntelCounterHandle` for an archive load and hands it back unowned; its
     * members are loaded over it afterwards.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Loads `mSim`, `mReconDB`, `mType`, then deserializes the
     * `CIntelPosHandle` base payload.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves `mSim` and `mReconDB` as unowned pointers, writes `mType`,
     * then serializes the `CIntelPosHandle` base payload.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Applies this counter-intel radius to matching foreign-army recon grids.
     */
    void AddViz() override;

    /**
     * Removes this counter-intel radius from matching foreign-army recon grids.
     */
    void SubViz() override;

    /**
     * Runs non-virtual destructor body and conditionally frees the object
     * allocation when `shouldDelete & 1` is set.
     */
    void Destroy(int shouldDelete) override;

    Sim* mSim;            // +0x24
    IAiReconDB* mReconDB; // +0x28
    EIntelCounter mType;  // +0x2C
  };

#if SCFA_ARCH_X86
  SCFA_LAYOUT_ASSERT(sizeof(CIntelCounterHandle) == 0x30, "CIntelCounterHandle size must be 0x30");
  SCFA_LAYOUT_ASSERT(offsetof(CIntelCounterHandle, mSim) == 0x24, "CIntelCounterHandle::mSim offset must be 0x24");
  SCFA_LAYOUT_ASSERT(
    offsetof(CIntelCounterHandle, mReconDB) == 0x28,
    "CIntelCounterHandle::mReconDB offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CIntelCounterHandle, mType) == 0x2C, "CIntelCounterHandle::mType offset must be 0x2C");
#endif
} // namespace moho
