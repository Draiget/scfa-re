// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/SThreatTypeInfo.h"

#include "moho/sim/CInfluenceMap.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
} // namespace

namespace moho
{
  /**
   * Constructs the static descriptor on first call; the constructor is what performs the `PreRegisterRType`, so one
   * construction is the whole registration.
   */
  gpg::RType* preregister_SThreatTypeInfo()
  {
    static moho::SThreatTypeInfo sInstance;
    return &sInstance;
  }

  SThreatTypeInfo::SThreatTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(SThreat), this);
  }

  SThreatTypeInfo::~SThreatTypeInfo() = default;

  const char* SThreatTypeInfo::GetName() const
  {
    return "SThreat";
  }

  void SThreatTypeInfo::Init()
  {
    size_ = sizeof(SThreat);
    gpg::RType::Init();
    Finish();
  }
} // namespace moho

// Phase-1 pre-registration: CInfluenceMap caches SThreat::sType through
// gpg::LookupRType, so the descriptor must exist before that consumer runs.
// See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_SThreatTypeInfo_7179b0,
  moho::preregister_SThreatTypeInfo
)
