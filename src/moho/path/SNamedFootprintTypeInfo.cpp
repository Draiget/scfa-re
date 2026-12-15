// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/path/SNamedFootprintTypeInfo.h"

#include <cstddef>
#include <typeinfo>

#include "gpg/core/reflection/RListType.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "moho/path/SNamedFootprint.h"

namespace moho
{
  SCFA_LAYOUT_ASSERT(sizeof(gpg::RListType<SNamedFootprint>) == 0x64, "RListType<SNamedFootprint> size must be 0x64");

  SNamedFootprintTypeInfo::SNamedFootprintTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(SNamedFootprint), this);
  }

  /**
   * Releases the reflected field and base vector storage.
   */
  SNamedFootprintTypeInfo::~SNamedFootprintTypeInfo() = default;

  /**
   * Returns the reflected type label for `SNamedFootprint`.
   */
  const char* SNamedFootprintTypeInfo::GetName() const
  {
    return "SNamedFootprint";
  }

  /**
   * Sets the reflected size, installs the base and fields, and finalizes the
   * type.
   */
  void SNamedFootprintTypeInfo::Init()
  {
    size_ = sizeof(SNamedFootprint);
    gpg::RType::Init();
    AddFields(this);
    Finish();
  }

  /**
   * Registers `SFootprint` as this type's reflected base at offset 0, looking
   * its type up once into `SFootprint::sType`.
   */
  void SNamedFootprintTypeInfo::AddBase_SFootprint(
    gpg::RType* const typeInfo
  )
  {
    if (SFootprint::sType == nullptr) {
      SFootprint::sType = gpg::LookupRType(typeid(SFootprint));
    }

    gpg::RType* const baseType = SFootprint::sType;
    typeInfo->AddBase(gpg::RField{baseType->GetName(), baseType, 0, 0, nullptr});
  }

  /**
   * The `SFootprint` base, then `Name` and `Index`.
   */
  void SNamedFootprintTypeInfo::AddFields(
    gpg::RType* const typeInfo
  )
  {
    AddBase_SFootprint(typeInfo);
    typeInfo->AddField<fa::string>("Name", offsetof(SNamedFootprint, mName));
    typeInfo->AddField<int>("Index", offsetof(SNamedFootprint, mIndex));
  }

  /**
   * Constructs the `SNamedFootprintTypeInfo` static, which preregisters it, and
   * returns it.
   */
  gpg::RType* preregister_SNamedFootprintTypeInfo()
  {
    static SNamedFootprintTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Preregisters `SNamedFootprint` RTTI.
   */
  void register_SNamedFootprintTypeInfoStartup()
  {
    (void)preregister_SNamedFootprintTypeInfo();
  }

  /**
   * Constructs the `gpg::RListType<SNamedFootprint>` static, which preregisters
   * it for `typeid(fa::list<SNamedFootprint>)`, and returns it.
   */
  gpg::RType* preregister_SNamedFootprintListTypeInfo()
  {
    static gpg::RListType<SNamedFootprint> sInstance;
    return &sInstance;
  }

  /**
   * Preregisters `fa::list<SNamedFootprint>` RTTI.
   */
  void register_SNamedFootprintListTypeInfoStartup()
  {
    (void)preregister_SNamedFootprintListTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SNamedFootprintTypeInfoStartup_dd003b,
  moho::register_SNamedFootprintTypeInfoStartup
)
GPG_PREREGISTER_INIT(
  register_SNamedFootprintListTypeInfoStartup_dd003b,
  moho::register_SNamedFootprintListTypeInfoStartup
)
