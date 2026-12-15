// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CAiFormationDBImplTypeInfo : public gpg::RType
  {
  public:
    /**
     * Preregisters `CAiFormationDBImpl` RTTI so lookup resolves to this type
     * helper.
     */
    CAiFormationDBImplTypeInfo();

    ~CAiFormationDBImplTypeInfo() override;

    [[nodiscard]]
    const char* GetName() const override;

    void Init() override;

    /**
     * Registers `IAiFormationDB` as this type's reflected base at offset 0.
     */
    static void AddBase_IAiFormationDB(gpg::RType* typeInfo);

  private:
    /**
     * Wires `newRef/ctorRef/delete/dtr` callback lanes for
     * `CAiFormationDBImpl` reflection ownership.
     */
    static gpg::RType* InitializeAllocationCallbacks(gpg::RType* typeInfo);

    /**
     * Allocates a reflected `CAiFormationDBImpl`, clears its owned AI-sim lane,
     * and returns the object as a typed `gpg::RRef`.
     */
    static gpg::RRef NewRef();

    /**
     * Placement-constructs one `CAiFormationDBImpl` in caller storage, resets
     * its owned sim lane, and returns a typed `gpg::RRef`.
     */
    static gpg::RRef CtrRef(void* objectStorage);

    /**
     * Runs deleting-dtor behavior for one reflected `CAiFormationDBImpl`
     * storage lane.
     */
    static void Delete(void* objectStorage);

    /**
     * Runs in-place teardown for one reflected `CAiFormationDBImpl` storage
     * lane without freeing the backing allocation.
     */
    static void Destruct(void* objectStorage);
  };

  SCFA_LAYOUT_ASSERT(sizeof(CAiFormationDBImplTypeInfo) == 0x64, "CAiFormationDBImplTypeInfo size must be 0x64");

  /**
   * Constructs startup-owned `CAiFormationDBImplTypeInfo` storage and installs
   * process-exit cleanup.
   */
  void register_CAiFormationDBImplTypeInfo();

} // namespace moho
