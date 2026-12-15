// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/containers/FastVector.h"
#include "gpg/core/reflection/Reflection.h"
#include "legacy/containers/Vector.h"
#include "moho/misc/WeakPtr.h"

namespace moho
{
  class Entity;

  struct WeakPtr_Entity
  {
    /**
     * Deserializes one `WeakPtr<Entity>` payload from tracked pointer lanes.
     */
    static void Deserialize(gpg::ReadArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);

    /**
     * Serializes one `WeakPtr<Entity>` payload as an unowned tracked pointer.
     */
    static void Serialize(gpg::WriteArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);
  };

  template <class T>
  class RWeakPtrType;

  template <>
  class RWeakPtrType<Entity> final : public gpg::RType, public gpg::RIndexed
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

  SCFA_LAYOUT_ASSERT(sizeof(RWeakPtrType<Entity>) == 0x68, "RWeakPtrType<Entity> size must be 0x68");
} // namespace moho

namespace gpg
{
  template <class T>
  class RFastVectorType;

  template <class T>
  class RVectorType;

  template <>
  class RVectorType<moho::Entity*> final : public gpg::RType, public gpg::RIndexed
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

  SCFA_LAYOUT_ASSERT(sizeof(RVectorType<moho::Entity*>) == 0x68, "RVectorType<Entity*> size must be 0x68");

  /**
   * Reflection/indexing adapter for `gpg::fastvector<moho::Entity*>`.
   */
  template <>
  class RFastVectorType<moho::Entity*> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~RFastVectorType() override;

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;

    void Init() override;

    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(RFastVectorType<moho::Entity*>) == 0x68, "RFastVectorType<Entity*> size must be 0x68");
} // namespace gpg

namespace moho
{
  /**
   * Constructs and preregisters RTTI for `WeakPtr<Entity>`.
   */
  [[nodiscard]] gpg::RType* register_WeakPtr_Entity_Type_00();

  /**
   * Registers `WeakPtr<Entity>` reflection.
   */
  void register_WeakPtr_Entity_Type();

  /**
   * Constructs and preregisters RTTI for `vector<Entity*>`.
   */
  [[nodiscard]] gpg::RType* register_VectorEntityPtr_Type_00();

  /**
   * Registers `vector<Entity*>` reflection.
   */
  void register_VectorEntityPtr_Type();

  /**
   * Constructs and preregisters RTTI for `fastvector<Entity*>`.
   */
  [[nodiscard]] gpg::RType* register_FastVectorEntityPtrType_00();

  /**
   * Registers `fastvector<Entity*>` reflection.
   */
  void register_FastVectorEntityPtrType();
} // namespace moho
