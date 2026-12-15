// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "RBeamBlueprint.h"

#include <typeinfo>

#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/containers/WriteArchive.h"
#include "moho/resource/RResId.h"
#include "moho/sim/RRuleGameRules.h"

namespace moho
{
  gpg::RType* RBeamBlueprint::sType = nullptr;

  /**
   * Initializes base effect-blueprint ownership lanes and beam defaults:
   * length/lifetime/thickness, texture/color ramps, LOD cutoff, and blend mode.
   */
  RBeamBlueprint::RBeamBlueprint()
  {
    mOwnerRules = nullptr;
    BlueprintId = RResId{};

    Length = 10.0f;
    Lifetime = 1.0f;
    Thickness = 1.0f;
    UShift = 0.0f;
    VShift = 0.0f;

    HighFidelity = 1u;
    MedFidelity = 1u;
    LowFidelity = 1u;

    TextureName = fa::string{};
    StartColor = Vector4f(1.0f, 1.0f, 1.0f, 0.0f);
    EndColor = Vector4f(1.0f, 1.0f, 1.0f, 0.0f);

    LODCutoff = 200.0f;
    RepeatRate = 0.0f;
    BlendMode = 3;
  }

  /**
   * Releases beam texture string storage and resets base resource-id storage.
   */
  RBeamBlueprint::~RBeamBlueprint()
  {
    TextureName.tidy(true, 0U);
    BlueprintId.name.tidy(true, 0U);
  }

  /**
   * Returns cached reflection descriptor for `RBeamBlueprint`.
   */
  gpg::RType* RBeamBlueprint::GetClass() const
  {
    if (!sType) {
      sType = gpg::LookupRType(typeid(RBeamBlueprint));
    }
    return sType;
  }

  /**
   * Packs `{this, GetClass()}` as a reflection reference handle.
   */
  gpg::RRef RBeamBlueprint::GetDerivedObjectRef()
  {
    return gpg::MakeSelfRef(this);
  }

  /**
   * Beam cast hook for effect-blueprint unions. Returns `this`.
   */
  RBeamBlueprint* RBeamBlueprint::IsBeam()
  {
    return this;
  }
} // namespace moho

namespace moho
{
  void RBeamBlueprint::MemberConstruct(
    gpg::ReadArchive& archive,
    const int,
    const gpg::RRef&,
    gpg::SerConstructResult& result
  )
  {
    RRuleGameRules* rules = nullptr;
    const gpg::RRef owner{};
    archive.ReadPointer(&rules, &owner);
    fa::string id;
    archive.ReadString(&id);
    RResId resId{};
    gpg::STR_CopyFilename(&resId.name, &id);
    result.SetOwned(gpg::MakeRRef(rules->GetBeamBlueprint(resId)), 1u);
  }

  void RBeamBlueprint::MemberSaveConstructArgs(
    gpg::WriteArchive& archive,
    const int,
    const gpg::RRef&,
    gpg::SerSaveConstructArgsResult& result
  )
  {
    archive.WritePointer(mOwnerRules, gpg::TrackedPointerState::Unowned, gpg::RRef{});
    archive.WriteString(&BlueprintId.name);
    result.SetOwned(1u);
  }

  struct RBeamBlueprintSaveConstruct : gpg::SerSaveConstructHelper<RBeamBlueprint>
  {};

  struct RBeamBlueprintConstruct : gpg::SerConstructHelper<RBeamBlueprint>
  {};
} // namespace moho

namespace
{
  moho::RBeamBlueprintSaveConstruct gRBeamBlueprintSaveConstruct;

  moho::RBeamBlueprintConstruct gRBeamBlueprintConstruct;
} // namespace
