// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"
#include "moho/misc/WeakPtr.h"

namespace moho
{
  class IEffect;

  /**
   * Rebinds one `WeakPtr<IEffect>` node to a new owner-link slot and relinks
   * it at the head of the destination owner's intrusive weak chain.
   */
  [[nodiscard]] WeakPtr<IEffect>* RelinkWeakPtrIEffect(WeakPtr<IEffect>* weak, IEffect* effect) noexcept;

  struct WeakPtr_IEffect
  {
    /**
     * Deserializes one `WeakPtr<IEffect>` payload from a tracked pointer lane.
     */
    static void Deserialize(gpg::ReadArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);

    /**
     * Serializes one `WeakPtr<IEffect>` payload as an unowned tracked pointer.
     */
    static void Serialize(gpg::WriteArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);
  };

  template <class T>
  class RWeakPtrType;

  template <>
  class RWeakPtrType<IEffect> final : public gpg::RType, public gpg::RIndexed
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

  SCFA_LAYOUT_ASSERT(sizeof(RWeakPtrType<IEffect>) == 0x68, "RWeakPtrType<IEffect> size must be 0x68");

  /**
   * Constructs/preregisters RTTI for `WeakPtr<IEffect>`.
   */
  [[nodiscard]] gpg::RType* register_WeakPtr_IEffect_Type_00();

  /**
   * Registers `WeakPtr<IEffect>` reflection and installs process-exit teardown.
   */
  void register_WeakPtr_IEffect_Type();
} // namespace moho
