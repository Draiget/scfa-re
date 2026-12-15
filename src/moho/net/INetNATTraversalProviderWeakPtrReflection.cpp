// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/net/INetNATTraversalProviderWeakPtrReflection.h"

#include <cstdint>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/String.h"
#include "gpg/core/utils/Global.h"

namespace
{
  using WeakProviderPtr = std::weak_ptr<moho::INetNATTraversalProvider>;

  [[nodiscard]] gpg::RType* CachedProviderType()
  {
    return moho::INetNATTraversalProvider::StaticGetClass();
  }

  [[nodiscard]] gpg::RRef MakeWeakProviderRef(
    WeakProviderPtr* weakProvider
  )
  {
    gpg::RRef out{};
    out.mObj = weakProvider;
    out.mType = gpg::RTypeOf<WeakProviderPtr>();
    return out;
  }

  /**
   * Upcasts generic reflection reference to weak-pointer storage or throws on
   * type mismatch.
   */
  [[nodiscard]] WeakProviderPtr* TryUpcastWeakProviderOrThrow(
    const gpg::RRef& source
  )
  {
    const gpg::RRef upcast = gpg::REF_UpcastPtr(source, gpg::RTypeOf<WeakProviderPtr>());
    if (!upcast.mObj) {
      throw std::bad_cast{};
    }
    return static_cast<WeakProviderPtr*>(upcast.mObj);
  }

  /**
   * Builds reflected object reference for NAT traversal provider pointer and
   * preserves most-derived complete-object pointer semantics.
   */
  [[nodiscard]] gpg::RRef MakeProviderRef(
    moho::INetNATTraversalProvider* provider
  )
  {
    gpg::RRef out{};
    out.mObj = nullptr;
    out.mType = CachedProviderType();
    if (!provider) {
      return out;
    }

    gpg::RType* dynamicType = CachedProviderType();
    try {
      dynamicType = gpg::LookupRType(typeid(*provider));
    } catch (...) {
      dynamicType = CachedProviderType();
    }

    std::int32_t baseOffset = 0;
    const bool isDerived = dynamicType->IsDerivedFrom(CachedProviderType(), &baseOffset);
    GPG_ASSERT(isDerived);
    if (!isDerived) {
      out.mObj = provider;
      out.mType = dynamicType;
      return out;
    }

    out.mObj = gpg::CompleteObject(provider, baseOffset);
    out.mType = dynamicType;
    return out;
  }

  gpg::RRef NewWeakProviderRef()
  {
    return MakeWeakProviderRef(new WeakProviderPtr{});
  }

  gpg::RRef CopyWeakProviderRef(
    gpg::RRef* sourceRef
  )
  {
    auto* const weakProvider = new WeakProviderPtr{};
    if (sourceRef) {
      *weakProvider = *TryUpcastWeakProviderOrThrow(*sourceRef);
    }
    return MakeWeakProviderRef(weakProvider);
  }

  void DeleteWeakProvider(
    void* storage
  )
  {
    delete static_cast<WeakProviderPtr*>(storage);
  }

  gpg::RRef CtorWeakProviderRef(
    void* storage
  )
  {
    auto* const weakProvider = static_cast<WeakProviderPtr*>(storage);
    if (weakProvider) {
      new (weakProvider) WeakProviderPtr{};
    }
    return MakeWeakProviderRef(weakProvider);
  }

  gpg::RRef MoveWeakProviderRef(
    void* storage,
    gpg::RRef* sourceRef
  )
  {
    auto* const weakProvider = static_cast<WeakProviderPtr*>(storage);
    if (weakProvider) {
      new (weakProvider) WeakProviderPtr{};
      if (sourceRef) {
        *weakProvider = *TryUpcastWeakProviderOrThrow(*sourceRef);
      }
    }
    return MakeWeakProviderRef(weakProvider);
  }

  void DtrWeakProvider(
    void* storage
  )
  {
    auto* const weakProvider = static_cast<WeakProviderPtr*>(storage);
    if (weakProvider) {
      weakProvider->~WeakProviderPtr();
    }
  }

  gpg::RWeakPointerType<moho::INetNATTraversalProvider> gWeakProviderType;

  struct WeakProviderTypeRegistration
  {
    WeakProviderTypeRegistration()
    {
      gpg::PreRegisterRType(typeid(WeakProviderPtr), &gWeakProviderType);
    }
  };

  WeakProviderTypeRegistration gWeakProviderTypeRegistration;
} // namespace

gpg::RType* gpg::ResolveWeakPtrINetNATTraversalProviderType()
{
  return gpg::LookupRType(typeid(WeakProviderPtr));
}

/**
 * Builds one reflected `boost::weak_ptr<moho::INetNATTraversalProvider>` reference: stores the weak-pointer storage
 * address in `out->mObj` and the lazily-resolved cached `boost::weak_ptr<...>` `RType*` in `out->mType`.
 */
gpg::RRef* gpg::RRef_weak_ptr_INetNATTraversalProvider(
  gpg::RRef* const out,
  std::weak_ptr<moho::INetNATTraversalProvider>* const provider
)
{
  if (!out) {
    return nullptr;
  }
  *out = MakeWeakProviderRef(provider);
  return out;
}

gpg::RWeakPointerType<moho::INetNATTraversalProvider>::~RWeakPointerType() = default;

const char* gpg::RWeakPointerType<moho::INetNATTraversalProvider>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("weak_ptr<%s>", CachedProviderType()->GetName());
  return sName.c_str();
}

fa::string gpg::RWeakPointerType<moho::INetNATTraversalProvider>::GetLexical(
  const gpg::RRef& ref
) const
{
  auto* const weakProvider = static_cast<const WeakProviderPtr*>(ref.mObj);
  if (!weakProvider) {
    return fa::string("NULL");
  }

  const std::shared_ptr<moho::INetNATTraversalProvider> locked = weakProvider->lock();
  if (!locked) {
    return fa::string("NULL");
  }

  const gpg::RRef providerRef = MakeProviderRef(locked.get());
  if (!providerRef.mObj) {
    return fa::string("NULL");
  }

  const fa::string inner = providerRef.GetLexical();
  return gpg::STR_Printf("[%s]", inner.c_str());
}

void gpg::RWeakPointerType<moho::INetNATTraversalProvider>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(std::weak_ptr<moho::INetNATTraversalProvider>) == 0x08,
    "boost::weak_ptr<moho::INetNATTraversalProvider> is 0x08 bytes on x86"
  );
  size_ = sizeof(std::weak_ptr<moho::INetNATTraversalProvider>);
  newRefFunc_ = &NewWeakProviderRef;
  cpyRefFunc_ = &CopyWeakProviderRef;
  deleteFunc_ = &DeleteWeakProvider;
  ctorRefFunc_ = &CtorWeakProviderRef;
  movRefFunc_ = &MoveWeakProviderRef;
  dtrFunc_ = &DtrWeakProvider;
}
