// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/animation/CAniSkel.h"

namespace gpg
{
  class ReadArchive;
  class RRef;
  class SerConstructResult;
  class SerSaveConstructArgsResult;
  class WriteArchive;
} // namespace gpg

namespace moho
{
  class CAniDefaultSkel : public CAniSkel
  {
  public:
    /**
     * Hands back the one default skeleton, shared. Inlined into
     * `SerConstructHelper<CAniDefaultSkel>::Construct`.
     */
    static void
    MemberConstruct(gpg::ReadArchive& archive, int version, const gpg::RRef& ownerRef, gpg::SerConstructResult& result);

    /**
     * Saves nothing but the ownership (owned). Inlined into
     * `SerSaveConstructHelper<CAniDefaultSkel>::SaveConstructArgs`.
     */
    void MemberSaveConstructArgs(
      gpg::WriteArchive& archive,
      int version,
      const gpg::RRef& ownerRef,
      gpg::SerSaveConstructArgsResult& result
    );

    static gpg::RType* sType;

    /**
     * Initializes the process-default skeleton with one `Root` bone and one
     * matching bone-name index entry, then rebuilds bounds.
     */
    CAniDefaultSkel();

    ~CAniDefaultSkel() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CAniDefaultSkel) == 0x2C, "CAniDefaultSkel size must be 0x2C");
} // namespace moho
