// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/IdPoolTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "moho/sim/IdPool.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace moho
{
  void register_IdPoolTypeInfo();
}

namespace
{
  [[nodiscard]] moho::IdPoolTypeInfo* AcquireIdPoolTypeInfo()
  {
    static moho::IdPoolTypeInfo sInstance;
    return &sInstance;
  }

  template <class TObject>
  [[nodiscard]] gpg::RRef MakeReflectionRef(
    TObject* const object,
    gpg::RType* const type
  )
  {
    gpg::RRef ref{};
    ref.mObj = object;
    ref.mType = type;
    return ref;
  }

  void DestroyIdPoolMembers(
    moho::IdPool& pool
  )
  {
    pool.mSubRes2.Reset();
    pool.mReleasedLows.mWords.ResetStorageToInline();
  }

  struct IdPoolTypeInfoRegistration
  {
    IdPoolTypeInfoRegistration()
    {
      moho::register_IdPoolTypeInfo();
    }
  };

  IdPoolTypeInfoRegistration gIdPoolTypeInfoRegistration;
} // namespace

namespace moho
{
  /**
   * Constructs the startup `IdPoolTypeInfo` object, which preregisters it.
   */
  void register_IdPoolTypeInfo()
  {
    (void)AcquireIdPoolTypeInfo();
  }

  IdPoolTypeInfo::IdPoolTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(IdPool), this);
  }

  IdPoolTypeInfo::~IdPoolTypeInfo() = default;

  const char* IdPoolTypeInfo::GetName() const
  {
    return "IdPool";
  }

  void IdPoolTypeInfo::Init()
  {
    size_ = sizeof(IdPool);
    newRefFunc_ = &IdPoolTypeInfo::NewRef;
    ctorRefFunc_ = &IdPoolTypeInfo::CtrRef;
    deleteFunc_ = &IdPoolTypeInfo::Delete;
    dtrFunc_ = &IdPoolTypeInfo::Destruct;
    gpg::RType::Init();
    Finish();
  }

  gpg::RRef IdPoolTypeInfo::NewRef()
  {
    IdPool* const object = new (std::nothrow) IdPool();
    return MakeReflectionRef(object, gpg::CachedLookup<moho::IdPool>(moho::IdPool::sType));
  }

  gpg::RRef IdPoolTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<IdPool*>(objectStorage);
    if (object) {
      new (object) IdPool();
    }
    return MakeReflectionRef(object, gpg::CachedLookup<moho::IdPool>(moho::IdPool::sType));
  }

  void IdPoolTypeInfo::Delete(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<IdPool*>(objectStorage);
    if (!object) {
      return;
    }

    DestroyIdPoolMembers(*object);
    ::operator delete(object);
  }

  void IdPoolTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<IdPool*>(objectStorage);
    if (!object) {
      return;
    }

    DestroyIdPoolMembers(*object);
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_IdPoolTypeInfo_7d0278,
  moho::register_IdPoolTypeInfo
)
