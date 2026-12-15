// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "gpg/core/reflection/Reflection.h"
#include "moho/ai/IFormationInstance.h"
#include "moho/misc/CountedObject.h"

namespace gpg
{
  /**
   * Builds a reflected reference for `IFormationInstance*`, normalizing to the
   * runtime-derived owner type and adjusting the base subobject pointer.
   */
  RRef* RRef_IFormationInstance(RRef* out, moho::IFormationInstance* value);
} // namespace gpg

namespace moho
{
  template <class T>
  class RCountedPtrType;

  template <>
  class RCountedPtrType<moho::IFormationInstance> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    /**
     * Constructs and preregisters the reflected descriptor for `CountedPtr<IFormationInstance>`.
     */
    RCountedPtrType();

    ~RCountedPtrType() override;

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;

    [[nodiscard]] const gpg::RIndexed* IsPointer() const override;

    /**
     * Binds the shared-pointer serializer callbacks and reflected size metadata.
     */
    void Init() override;

    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    static void SerLoad(gpg::ReadArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);

    static void SerSave(gpg::WriteArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RCountedPtrType<moho::IFormationInstance>) == 0x68,
    "RCountedPtrType<IFormationInstance> size must be 0x68"
  );

  /**
   * Ensures the counted-pointer descriptor is constructed.
   */
  void register_IFormationInstanceCountedPtrReflection();
} // namespace moho
