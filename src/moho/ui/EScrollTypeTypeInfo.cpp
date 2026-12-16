// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ui/EScrollTypeTypeInfo.h"

#include <utility>
#include <cstdint>
#include <typeinfo>

#include "scfa/core/reflection/Reflection.h"
#include "scfa/core/reflection/StaticInitPhase.h"

namespace
{
} // namespace

namespace moho
{
  /**
   * Constructs the static descriptor on first call; the constructor is what performs the `PreRegisterRType`, so one
   * construction is the whole registration.
   */
  scfa::REnumType* preregister_EScrollTypeTypeInfo()
  {
    static moho::EScrollTypeTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Preregisters the reflected `EScrollType` enum metadata.
   */
  EScrollTypeTypeInfo::EScrollTypeTypeInfo()
  {
    scfa::PreRegisterRType(typeid(EScrollType), this);
  }

  EScrollTypeTypeInfo::~EScrollTypeTypeInfo() = default;

  const char* EScrollTypeTypeInfo::GetName() const
  {
    return "EScrollType";
  }

  void EScrollTypeTypeInfo::Init()
  {
    size_ = sizeof(EScrollType);
    scfa::RType::Init();
    AddEnums();
    Finish();
  }

  void EScrollTypeTypeInfo::AddEnums()
  {
    mPrefix = "SCROLLTYPE_";

    AddEnum(StripPrefix("SCROLLTYPE_None"), std::to_underlying(SCROLLTYPE_None));
    AddEnum(StripPrefix("SCROLLTYPE_PingPong"), std::to_underlying(SCROLLTYPE_PingPong));
    AddEnum(StripPrefix("SCROLLTYPE_Manual"), std::to_underlying(SCROLLTYPE_Manual));
    AddEnum(StripPrefix("SCROLLTYPE_MotionDerived"), std::to_underlying(SCROLLTYPE_MotionDerived));
  }
} // namespace moho

namespace
{
  /**
   * Confirmed via raw asm: default-constructs `scfa::SerHelperBase`, installs the
   * `PrimitiveSerHelper<EScrollType,int>` vtable -- modeled by the template's own real
   * destructor, no explicit `atexit` call needed.
   *
   * It is a vtable-slot-0 target shared by both the real `PrimitiveSerHelper< EScrollType,int>`
   * vtable and the dead, zero-writer `SerSaveLoadHelper< EScrollType>` sibling vtable, same
   * pattern as ESquadClass/EThreatType. The `ArchiveSerialization.cpp` free function wrapped
   * around that address has zero source-level callers in `src/ **` (2026-08-26
   * ArchiveSerialization dead-duplicate audit) and is left untouched, out of scope for this
   * pass -- it does not compete with this instantiation, it is simply an orphaned, mis-shaped
   * model of the same underlying `Init()`.
   *
   * This self-registering template instantiation is the actual, live wiring.
   */
  scfa::PrimitiveSerHelper<moho::EScrollType, int> gEScrollTypePrimitiveSerializer;
} // namespace

// Phase-1 pre-registration: CTextureScroller caches the reflected EScrollType
// through scfa::LookupRType, so the descriptor must exist before that consumer
// runs. See StaticInitPhase.h.
SCFA_PREREGISTER_INIT(
  preregister_EScrollTypeTypeInfo_7771b0,
  moho::preregister_EScrollTypeTypeInfo
)
