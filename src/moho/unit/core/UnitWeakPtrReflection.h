// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"
#include "moho/misc/WeakPtr.h"

namespace moho
{
  class Unit;

  struct WeakPtr_Unit
  {
    /**
     * Deserializes one `WeakPtr<Unit>` payload from a tracked pointer lane.
     */
    static void Deserialize(gpg::ReadArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);

    /**
     * Serializes one `WeakPtr<Unit>` payload as an unowned tracked pointer.
     */
    static void Serialize(gpg::WriteArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);
  };

  template <class T>
  class RWeakPtrType;

  template <>
  class RWeakPtrType<Unit> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;

    [[nodiscard]] const gpg::RIndexed* IsPointer() const override;

    void Init() override;

    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(RWeakPtrType<Unit>) == 0x68, "RWeakPtrType<Unit> size must be 0x68");

  /**
   * Constructs/preregisters RTTI for `WeakPtr<Unit>`.
   */
  [[nodiscard]] gpg::RType* register_WeakPtr_Unit_Type_00();

  /**
   * Registers `WeakPtr<Unit>` reflection.
   */
  void register_WeakPtr_Unit_Type();
} // namespace moho
