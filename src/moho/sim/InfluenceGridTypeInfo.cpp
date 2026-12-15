// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/InfluenceGridTypeInfo.h"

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
  gpg::RType* preregister_InfluenceGridTypeInfo()
  {
    static moho::InfluenceGridTypeInfo sInstance;
    return &sInstance;
  }

  InfluenceGridTypeInfo::InfluenceGridTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(InfluenceGrid), this);
  }

  InfluenceGridTypeInfo::~InfluenceGridTypeInfo() = default;

  const char* InfluenceGridTypeInfo::GetName() const
  {
    return "InfluenceGrid";
  }

  void InfluenceGridTypeInfo::Init()
  {
    size_ = sizeof(InfluenceGrid);
    gpg::RType::Init();
    Finish();
  }
} // namespace moho

// Phase-1 pre-registration: InfluenceGridSerializer and CInfluenceMap resolve
// InfluenceGrid through gpg::LookupRType, so the descriptor must exist before
// those consumers run. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_InfluenceGridTypeInfo_717bb0,
  moho::preregister_InfluenceGridTypeInfo
)
