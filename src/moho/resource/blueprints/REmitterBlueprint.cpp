// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "REmitterBlueprint.h"

#include <new>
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
  gpg::RType* REmitterCurveKey::sType = nullptr;
  gpg::RType* REmitterBlueprintCurve::sType = nullptr;
  gpg::RType* REmitterBlueprint::sType = nullptr;

  /**
   * Returns cached reflection descriptor for `REmitterCurveKey`.
   */
  gpg::RType* REmitterCurveKey::GetClass() const
  {
    if (!sType) {
      sType = gpg::LookupRType(typeid(REmitterCurveKey));
    }
    return sType;
  }

  /**
   * Packs `{this, GetClass()}` as a reflection reference handle.
   */
  gpg::RRef REmitterCurveKey::GetDerivedObjectRef()
  {
    return gpg::MakeSelfRef(this);
  }

  /**
   * Runtime destructor for curve-key samples.
   */
  REmitterCurveKey::~REmitterCurveKey() = default;

  REmitterBlueprintCurve::REmitterBlueprintCurve() = default;

  /**
   * Returns cached reflection descriptor for `REmitterBlueprintCurve`.
   */
  gpg::RType* REmitterBlueprintCurve::GetClass() const
  {
    if (!sType) {
      sType = gpg::LookupRType(typeid(REmitterBlueprintCurve));
    }
    return sType;
  }

  /**
   * Packs `{this, GetClass()}` as a reflection reference handle.
   */
  gpg::RRef REmitterBlueprintCurve::GetDerivedObjectRef()
  {
    return gpg::MakeSelfRef(this);
  }

  /**
   * Nothing of its own: `~vector<REmitterCurveKey>` is the whole teardown,
   * and MSVC emits it. Both thunks funnel here.
   */
  REmitterBlueprintCurve::~REmitterBlueprintCurve() = default;

  /**
   * Default-constructs an emitter blueprint.
   */
  REmitterBlueprint::REmitterBlueprint() = default;

  /**
   * The MSVC8 codegen tears down `RampTextureName` (+0x268), `TextureName` (+0x24C), the 21 `REmitterBlueprintCurve`
   * subobjects in reverse declaration order (`RampSelectionCurve` +0x208 ...
   */
  REmitterBlueprint::~REmitterBlueprint() = default;

  /**
   * Returns cached reflection descriptor for `REmitterBlueprint`.
   */
  gpg::RType* REmitterBlueprint::GetClass() const
  {
    if (!sType) {
      sType = gpg::LookupRType(typeid(REmitterBlueprint));
    }
    return sType;
  }

  /**
   * Packs `{this, GetClass()}` as a reflection reference handle.
   */
  gpg::RRef REmitterBlueprint::GetDerivedObjectRef()
  {
    return gpg::MakeSelfRef(this);
  }

  /**
   * Emitter cast hook for effect-blueprint unions. Returns `this`.
   */
  REmitterBlueprint* REmitterBlueprint::IsEmitter()
  {
    return this;
  }
} // namespace moho

namespace moho
{
  void REmitterBlueprint::MemberConstruct(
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
    result.SetOwned(gpg::MakeRRef(rules->GetEmitterBlueprint(resId)), 1u);
  }

  void REmitterBlueprint::MemberSaveConstructArgs(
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

  struct REmitterBlueprintSaveConstruct : gpg::SerSaveConstructHelper<REmitterBlueprint>
  {};

  struct REmitterBlueprintConstruct : gpg::SerConstructHelper<REmitterBlueprint>
  {};
} // namespace moho

namespace
{
  moho::REmitterBlueprintSaveConstruct gREmitterBlueprintSaveConstruct;

  moho::REmitterBlueprintConstruct gREmitterBlueprintConstruct;
} // namespace
