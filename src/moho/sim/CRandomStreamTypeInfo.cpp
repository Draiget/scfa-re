// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/CRandomStreamTypeInfo.h"

#include <new>
#include <typeinfo>

#include "moho/sim/CRandomStream.h"

namespace
{
  /**
   * Allocates a default-constructed (seed 5489) CRandomStream and wraps it in
   * an RTTI ref.
   */
  [[nodiscard]] gpg::RRef NewRef()
  {
    auto* const stream = new (std::nothrow) moho::CRandomStream();

    gpg::RRef ref{};
    gpg::AssignCRandomStreamRef(&ref, stream);
    return ref;
  }

  /**
   * Default-constructs (seed 5489) a CRandomStream in caller storage before
   * wrapping it in an RTTI ref.
   */
  [[nodiscard]] gpg::RRef CtrRef(
    void* const storage
  )
  {
    moho::CRandomStream* const stream = storage ? new (storage) moho::CRandomStream() : nullptr;

    gpg::RRef ref{};
    gpg::AssignCRandomStreamRef(&ref, stream);
    return ref;
  }

  /**
   * Deletes a CRandomStream allocation when a reflected instance is released.
   */
  void Delete(
    void* const storage
  )
  {
    if (!storage) {
      return;
    }

    ::operator delete(storage);
  }

  /**
   * No-op destroy hook used by CRandomStream reflection metadata.
   */
  void Destruct(
    void*
  )
  {}
} // namespace

namespace moho
{
  CRandomStreamTypeInfo::CRandomStreamTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CRandomStream), this);
  }

  CRandomStreamTypeInfo::~CRandomStreamTypeInfo() = default;

  const char* CRandomStreamTypeInfo::GetName() const
  {
    return "CRandomStream";
  }

  void CRandomStreamTypeInfo::Init()
  {
    size_ = sizeof(CRandomStream);
    newRefFunc_ = &::NewRef;
    deleteFunc_ = &Delete;
    ctorRefFunc_ = &CtrRef;
    dtrFunc_ = &Destruct;
    gpg::RType::Init();
    Finish();
  }
} // namespace moho
