// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/ESiloTypeTypeInfo.h"

#include <cstdlib>
#include <cstdint>
#include <new>
#include <typeinfo>
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  [[nodiscard]] moho::ESiloTypeTypeInfo* AcquireESiloTypeTypeInfo()
  {
    static moho::ESiloTypeTypeInfo sInstance;
    return &sInstance;
  }

  // singleton (self-registering via `__xc_a`; see ESiloTypeTypeInfo.h for the
  // real-ctor/atexit-target/dead-duplicate evidence).
  /**
   * A third writer for the same global's storage address -- same "dead sibling-writer" pattern
   * already documented for `EAlliance`/`ELayer`/`EVisibilityMode`/ `ESquadClass`/`EThreatType` on the
   * `PrimitiveSerHelper` template itself (see `Reflection.h`); already corrected to `skip` in the
   * progress DB by an earlier pass this session. There is no real `SerSaveLoadHelper<ESiloType>`
   * instance in this binary.
   *
   * Confirmed via raw asm: the real ctor default-constructs `gpg::SerHelperBase`, installs the
   * `PrimitiveSerHelper<ESiloType,int>` vtable -- modeled by the template's own real destructor, no
   * explicit `atexit` call needed.
   */
  gpg::PrimitiveSerHelper<moho::ESiloType, int> gESiloTypePrimitiveSerializer;
} // namespace

namespace moho
{
  ESiloTypeTypeInfo::~ESiloTypeTypeInfo() = default;

  const char* ESiloTypeTypeInfo::GetName() const
  {
    return "ESiloType";
  }

  void ESiloTypeTypeInfo::Init()
  {
    size_ = sizeof(ESiloType);
    gpg::RType::Init();
    Finish();
  }

  gpg::REnumType* preregister_ESiloTypeTypeInfo()
  {
    ESiloTypeTypeInfo* const typeInfo = AcquireESiloTypeTypeInfo();
    gpg::PreRegisterRType(typeid(ESiloType), typeInfo);
    return typeInfo;
  }

  void register_ESiloTypeTypeInfo()
  {
    (void)preregister_ESiloTypeTypeInfo();
  }
} // namespace moho

namespace
{
  struct ESiloTypeTypeInfoBootstrap
  {
    ESiloTypeTypeInfoBootstrap()
    {
      moho::register_ESiloTypeTypeInfo();
    }
  };

  [[maybe_unused]] ESiloTypeTypeInfoBootstrap gESiloTypeTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_ESiloTypeTypeInfo_9672e7,
  moho::register_ESiloTypeTypeInfo
)

GPG_PREREGISTER_INIT(
  preregister_ESiloTypeTypeInfo_9672e7,
  moho::preregister_ESiloTypeTypeInfo
)
