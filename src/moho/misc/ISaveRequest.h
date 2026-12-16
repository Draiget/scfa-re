// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "legacy/containers/String.h"

namespace scfa
{
  class WriteArchive;
}

namespace moho
{
  /**
   * Save request payload passed from `CSimDriver::Dispatch()` to request objects.
   */
  struct SSaveGameDispatchData
  {
    bool useSuggestedName = false;
    fa::string saveName;
  };
  SCFA_LAYOUT_ASSERT(
    offsetof(SSaveGameDispatchData, saveName) == 0x4,
    "SSaveGameDispatchData::saveName offset must be 0x4"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SSaveGameDispatchData) == 0x20, "SSaveGameDispatchData size must be 0x20");

  /**
   * Defines the save-request archive/finalize contract consumed by sim driver.
   */
  class ISaveRequest
  {
  public:
    virtual scfa::WriteArchive* GetArchive() = 0;

    virtual void Save(const SSaveGameDispatchData& data) = 0;

  protected:
    /**
     * Initializes one save-request base interface object.
     */
    ISaveRequest();

    ~ISaveRequest() = default;
  };

  SCFA_LAYOUT_ASSERT(sizeof(ISaveRequest) == 0x4, "ISaveRequest size must be 0x4");
} // namespace moho
