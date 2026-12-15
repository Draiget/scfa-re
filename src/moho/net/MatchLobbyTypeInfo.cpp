// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/net/MatchLobbyTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/net/MatchLobby.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  [[nodiscard]] moho::CMatchLobbyTypeInfo& GetCMatchLobbyTypeInfo() noexcept
  {
    static moho::CMatchLobbyTypeInfo sInstance;
    return sInstance;
  }

  /**
   * Registers `CScriptObject` as one reflected `CMatchLobby` base lane at
   * offset `+0x00`.
   */
  void AddCScriptObjectBaseToCMatchLobbyType(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CScriptObject>(typeInfo);
  }

  /**
   * Constructs the global CMatchLobby type descriptor.
   */
  void register_CMatchLobbyTypeInfo()
  {
    (void)GetCMatchLobbyTypeInfo();
  }

  struct CMatchLobbyTypeInfoRegistration
  {
    CMatchLobbyTypeInfoRegistration()
    {
      register_CMatchLobbyTypeInfo();
    }
  };

  [[maybe_unused]] CMatchLobbyTypeInfoRegistration gCMatchLobbyTypeInfoRegistration;
} // namespace

namespace moho
{
  CMatchLobbyTypeInfo::CMatchLobbyTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CMatchLobby), this);
  }

  CMatchLobbyTypeInfo::~CMatchLobbyTypeInfo() = default;

  const char* CMatchLobbyTypeInfo::GetName() const
  {
    return "CLobby";
  }

  void CMatchLobbyTypeInfo::Init()
  {
    size_ = sizeof(CMatchLobby);
    AddCScriptObjectBaseToCMatchLobbyType(this);
    gpg::RType::Init();
    Finish();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CMatchLobbyTypeInfo_2c77e3,
  register_CMatchLobbyTypeInfo
)
