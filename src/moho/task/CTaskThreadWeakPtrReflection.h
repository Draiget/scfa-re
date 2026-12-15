// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"
#include "moho/misc/WeakPtr.h"

namespace moho
{
  class CTaskThread;

  template <class T>
  class RWeakPtrType;

  struct WeakPtr_CTaskThread
  {
    /**
     * Loads one weak-pointer lane targeting `CTaskThread` and rebinds the
     * intrusive weak owner-link state.
     */
    static void Deserialize(gpg::ReadArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);

    /**
     * Saves one weak-pointer lane targeting `CTaskThread` as an unowned tracked
     * pointer record.
     */
    static void Serialize(gpg::WriteArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);
  };

  /**
   * Rebinds one `WeakPtr<CTaskThread>` node to the intrusive owner-link chain
   * of `thread` and returns the updated weak node.
   */
  [[nodiscard]] WeakPtr<CTaskThread>* RelinkWeakPtrCTaskThread(WeakPtr<CTaskThread>* weak, CTaskThread* thread);

  template <>
  class RWeakPtrType<CTaskThread> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~RWeakPtrType() override;

    RWeakPtrType();

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;

    [[nodiscard]] const gpg::RIndexed* IsPointer() const override;

    void Init() override;

    [[nodiscard]] gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    [[nodiscard]] size_t GetCount(void* obj) const override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(RWeakPtrType<CTaskThread>) == 0x68, "RWeakPtrType<CTaskThread> size must be 0x68");

  /**
   * Materializes the startup weak-pointer reflection descriptor for
   * `WeakPtr<CTaskThread>`.
   */
  void register_RWeakPtrType_CTaskThread();
} // namespace moho
