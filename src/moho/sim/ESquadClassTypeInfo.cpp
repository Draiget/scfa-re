// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/ESquadClassTypeInfo.h"

#include <utility>
#include <cstdint>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  /**
   * Constructs one static `ESquadClassTypeInfo` object and pre-registers RTTI
   * ownership for `ESquadClass`.
   */
  gpg::REnumType* ConstructESquadClassTypeInfo()
  {
    static moho::ESquadClassTypeInfo sInstance;
    gpg::PreRegisterRType(typeid(moho::ESquadClass), &sInstance);
    return &sInstance;
  }

  // singleton (see ESquadClassTypeInfo.h for the dead-duplicate-ctor and
  // dead-sibling-writer evidence).
  /**
   * A third writer for the same global's storage address -- same sibling-writer pattern already
   * documented for `EAlliance`/`ELayer`/`EVisibilityMode` on the template itself (see
   * `Reflection.h`). There is no real `SerSaveLoadHelper< ESquadClass>` instance in this binary;
   * only the `PrimitiveSerHelper` instantiation is ever constructed.
   *
   * The real ctor's tail pushes plain -- modeled by the template's own real destructor, no
   * explicit `atexit` call needed.
   */
  gpg::PrimitiveSerHelper<moho::ESquadClass, int> gESquadClassSerializer;
} // namespace

namespace moho
{
  ESquadClassTypeInfo::~ESquadClassTypeInfo() = default;

  const char* ESquadClassTypeInfo::GetName() const
  {
    return "ESquadClass";
  }

  void ESquadClassTypeInfo::Init()
  {
    size_ = sizeof(ESquadClass);
    gpg::RType::Init();
    AddEnums();
    Finish();
  }

  void ESquadClassTypeInfo::AddEnums()
  {
    mPrefix = "SQUADCLASS_";
    AddEnum(StripPrefix("SQUADCLASS_Unassigned"), std::to_underlying(ESquadClass::Unassigned));
    AddEnum(StripPrefix("SQUADCLASS_Attack"), std::to_underlying(ESquadClass::Attack));
    AddEnum(StripPrefix("SQUADCLASS_Artillery"), std::to_underlying(ESquadClass::Artillery));
    AddEnum(StripPrefix("SQUADCLASS_Guard"), std::to_underlying(ESquadClass::Guard));
    AddEnum(StripPrefix("SQUADCLASS_Support"), std::to_underlying(ESquadClass::Support));
    AddEnum(StripPrefix("SQUADCLASS_Scout"), std::to_underlying(ESquadClass::Scout));
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  ConstructESquadClassTypeInfo_542e07,
  ConstructESquadClassTypeInfo
)
