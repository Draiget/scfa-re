// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/SSessionSaveDataTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/sim/CWldSession.h"

#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] gpg::RRef MakeSSessionSaveDataRef(
    SSessionSaveData* const object
  )
  {
    gpg::RRef out{};
    out = gpg::MakeRRef<moho::SSessionSaveData>(object);
    return out;
  }

  [[nodiscard]] SSessionSaveDataTypeInfo& AcquireSSessionSaveDataTypeInfo()
  {
    static SSessionSaveDataTypeInfo sInstance;
    return sInstance;
  }

  struct SSessionSaveDataTypeInfoBootstrap
  {
    SSessionSaveDataTypeInfoBootstrap()
    {
      moho::register_SSessionSaveDataTypeInfoStartup();
    }
  };
  SSessionSaveDataTypeInfoBootstrap gSSessionSaveDataTypeInfoBootstrap;
} // namespace

SSessionSaveDataTypeInfo::SSessionSaveDataTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(SSessionSaveData), this);
}

SSessionSaveDataTypeInfo::~SSessionSaveDataTypeInfo() = default;

const char* SSessionSaveDataTypeInfo::GetName() const
{
  return "SSessionSaveData";
}

void SSessionSaveDataTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(moho::SSessionSaveData) == 0x0C, "moho::SSessionSaveData is 0x0C bytes on x86");
  size_ = sizeof(moho::SSessionSaveData);
  gpg::RType::Init();
  (void)gpg::BindRTypeLifecycleCallbacks(
    this,
    &SSessionSaveDataTypeInfo::NewRef,
    &SSessionSaveDataTypeInfo::CtrRef,
    &SSessionSaveDataTypeInfo::Delete,
    &SSessionSaveDataTypeInfo::Destruct
  );
  Finish();
}

gpg::RRef SSessionSaveDataTypeInfo::NewRef()
{
  SSessionSaveData* const object = new (std::nothrow) SSessionSaveData();
  return MakeSSessionSaveDataRef(object);
}

gpg::RRef SSessionSaveDataTypeInfo::CtrRef(
  void* const objectStorage
)
{
  auto* const object = gpg::ConstructInStorage<SSessionSaveData>(objectStorage);
  return MakeSSessionSaveDataRef(object);
}

void SSessionSaveDataTypeInfo::Delete(
  void* const objectStorage
)
{
  auto* const object = static_cast<SSessionSaveData*>(objectStorage);
  if (object == nullptr) {
    return;
  }

  delete object;
}

void SSessionSaveDataTypeInfo::Destruct(
  void* const objectStorage
)
{
  auto* const object = static_cast<SSessionSaveData*>(objectStorage);
  object->~SSessionSaveData();
}

void moho::register_SSessionSaveDataTypeInfoStartup()
{
  (void)AcquireSSessionSaveDataTypeInfo();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SSessionSaveDataTypeInfoStartup_c53156,
  moho::register_SSessionSaveDataTypeInfoStartup
)
