// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"
#include "moho/misc/WeakPtr.h"

namespace moho
{
  class CUnitCommand;

  struct WeakPtr_CUnitCommand
  {
    /**
     * Deserializes one `WeakPtr<CUnitCommand>` payload from a tracked pointer.
     */
    static void Deserialize(gpg::ReadArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);

    /**
     * Serializes one `WeakPtr<CUnitCommand>` payload as an unowned tracked pointer.
     */
    static void Serialize(gpg::WriteArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);
  };

  template <class T>
  class RWeakPtrType;

  template <>
  class RWeakPtrType<CUnitCommand> final : public gpg::RType, public gpg::RIndexed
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

  SCFA_LAYOUT_ASSERT(sizeof(RWeakPtrType<CUnitCommand>) == 0x68, "RWeakPtrType<CUnitCommand> size must be 0x68");

  /**
   * Constructs/preregisters RTTI for `WeakPtr<CUnitCommand>`.
   */
  [[nodiscard]] gpg::RType* register_WeakPtr_CUnitCommand_Type_00();

  /**
   * Registers `WeakPtr<CUnitCommand>` reflection.
   */
  void register_WeakPtr_CUnitCommand_Type();
} // namespace moho

namespace gpg
{
  template <class T>
  class RVectorType;

  template <>
  class RVectorType<moho::WeakPtr<moho::CUnitCommand>> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~RVectorType() override;

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;

    void Init() override;

    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RVectorType<moho::WeakPtr<moho::CUnitCommand>>) == 0x68,
    "RVectorType<WeakPtr<CUnitCommand>> size must be 0x68"
  );
} // namespace gpg

namespace moho
{
  /**
   * Constructs/preregisters RTTI for `vector<WeakPtr<CUnitCommand>>`.
   */
  [[nodiscard]] gpg::RType* register_WeakPtr_CUnitCommand_VectorType_00();

  /**
   * Registers `vector<WeakPtr<CUnitCommand>>` reflection.
   */
  void register_WeakPtr_CUnitCommand_VectorType();
} // namespace moho
