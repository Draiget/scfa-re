// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include <memory>
#include "legacy/containers/String.h"
#include "moho/animation/CAniSkel.h"

namespace scfa
{
  class RType;
}

namespace scfa
{
  class ReadArchive;
  class RRef;
  class SerConstructResult;
  class SerSaveConstructArgsResult;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  struct SScmFile;

  class CAniResourceSkel : public CAniSkel
  {
  public:
    /**
     * Reads the model path and hands back the skeleton of that model, shared.
     * Inlined into `SerConstructHelper<CAniResourceSkel>::Construct`.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Saves the model name as a mounted path.
     */
    void MemberSaveConstructArgs(
      scfa::WriteArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerSaveConstructArgsResult& result
    );

    static scfa::RType* sType;

    /**
     * Constructs the `CAniSkel` base from the SCM file (parses the skeleton), installs the `CAniResourceSkel` vtable,
     * and copies the resource name into `mName`.
     */
    CAniResourceSkel(const fa::string& name, const std::shared_ptr<const SScmFile>& file);

    ~CAniResourceSkel() override;

  public:
    fa::string mName; // +0x2C
  };

  SCFA_LAYOUT_ASSERT(offsetof(CAniResourceSkel, mName) == 0x2C, "CAniResourceSkel::mName offset must be 0x2C");
  SCFA_LAYOUT_ASSERT(sizeof(CAniResourceSkel) == 0x48, "CAniResourceSkel size must be 0x48");
} // namespace moho
