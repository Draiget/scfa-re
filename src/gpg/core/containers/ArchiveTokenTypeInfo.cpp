// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "gpg/core/containers/ArchiveTokenTypeInfo.h"

#include <utility>
#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{

  [[nodiscard]] gpg::ArchiveTokenTypeInfo* AcquireArchiveTokenTypeInfo()
  {
    static gpg::ArchiveTokenTypeInfo sInstance;
    return &sInstance;
  }

  struct ArchiveTokenTypeInfoBootstrap
  {
    ArchiveTokenTypeInfoBootstrap()
    {
      (void)gpg::register_ArchiveTokenTypeInfoStartup();
    }
  };

  [[maybe_unused]] ArchiveTokenTypeInfoBootstrap gArchiveTokenTypeInfoBootstrap;
} // namespace

namespace gpg
{
  ArchiveTokenTypeInfo::ArchiveTokenTypeInfo()
    : gpg::REnumType()
  {
    gpg::PreRegisterRType(typeid(ArchiveToken), this);
  }

  ArchiveTokenTypeInfo::~ArchiveTokenTypeInfo() = default;

  const char* ArchiveTokenTypeInfo::GetName() const
  {
    return "ArchiveToken";
  }

  void ArchiveTokenTypeInfo::Init()
  {
    size_ = sizeof(ArchiveToken);
    gpg::RType::Init();
    AddEnums();
    Finish();
  }

  void ArchiveTokenTypeInfo::AddEnums()
  {
    AddEnum(StripPrefix("OBJECT_TERMINATOR"), std::to_underlying(ArchiveToken::ObjectTerminator));
    AddEnum(StripPrefix("NEW_OBJECT_TOKEN"), std::to_underlying(ArchiveToken::NewObjectToken));
    AddEnum(StripPrefix("NULL_POINTER_TOKEN"), std::to_underlying(ArchiveToken::NullPointerToken));
    AddEnum(StripPrefix("EXISTING_POINTER_TOKEN"), std::to_underlying(ArchiveToken::ExistingPointerToken));
    AddEnum(StripPrefix("OBJECT_START"), std::to_underlying(ArchiveToken::ObjectStart));
  }

  void register_ArchiveTokenTypeInfoStartup()
  {
    (void)AcquireArchiveTokenTypeInfo();
  }
} // namespace gpg

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_ArchiveTokenTypeInfoStartup_20b238,
  gpg::register_ArchiveTokenTypeInfoStartup
)
