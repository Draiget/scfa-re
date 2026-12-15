// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/net/ENetProtocolTypeInfo.h"

#include <utility>
#include <cstdlib>
#include <cstdint>
#include <new>
#include <typeinfo>

#include "moho/net/NetTransportEnums.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  [[nodiscard]] moho::ENetProtocolTypeInfo& GetENetProtocolTypeInfo() noexcept
  {
    static moho::ENetProtocolTypeInfo sInstance;
    return sInstance;
  }

} // namespace

namespace moho
{
  ENetProtocolTypeInfo::ENetProtocolTypeInfo()
    : gpg::REnumType()
  {
    gpg::PreRegisterRType(typeid(ENetProtocolType), this);
  }

  ENetProtocolTypeInfo::~ENetProtocolTypeInfo() = default;

  const char* ENetProtocolTypeInfo::GetName() const
  {
    return "ENetProtocol";
  }

  void ENetProtocolTypeInfo::Init()
  {
    size_ = sizeof(ENetProtocolType);
    gpg::RType::Init();
    AddEnums();
    Finish();
  }

  void ENetProtocolTypeInfo::AddEnums()
  {
    mPrefix = "NETPROTO_";
    AddEnum(StripPrefix("NETPROTO_None"), std::to_underlying(ENetProtocolType::kNone));
    AddEnum(StripPrefix("NETPROTO_TCP"), std::to_underlying(ENetProtocolType::kTcp));
    AddEnum(StripPrefix("NETPROTO_UDP"), std::to_underlying(ENetProtocolType::kUdp));
  }

  void register_ENetProtocolTypeInfo()
  {
    (void)GetENetProtocolTypeInfo();
  }
} // namespace moho

namespace
{
  struct ENetProtocolTypeInfoBootstrap
  {
    ENetProtocolTypeInfoBootstrap()
    {
      moho::register_ENetProtocolTypeInfo();
    }
  };

  ENetProtocolTypeInfoBootstrap gENetProtocolTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_ENetProtocolTypeInfo_691d12,
  moho::register_ENetProtocolTypeInfo
)
