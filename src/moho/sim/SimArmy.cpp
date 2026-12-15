// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "SimArmy.h"

#include <cstddef>
#include <new>
#include <typeinfo>

#include "gpg/core/reflection/Reflection.h"
#include "moho/sim/SSTIArmyConstantData.h"

namespace moho
{
  gpg::RType* IArmy::sType = nullptr;
  gpg::RType* SimArmy::sType = nullptr;
  gpg::RType* SimArmy::sPointerType = nullptr;

  gpg::RType* IArmy::StaticGetClass()
  {
    if (!sType) {
      sType = gpg::LookupRType(typeid(IArmy));
    }
    return sType;
  }

  /**
   * Constructs the two replicated payload members, constant data then
   * variable data.
   */
  IArmy::IArmy()
    : mConstDat()
    , mVarDat()
  {}

  gpg::RType* SimArmy::StaticGetClass()
  {
    if (!sType) {
      sType = gpg::LookupRType(typeid(SimArmy));
    }
    return sType;
  }

  /**
   * Constructs the +0x08 `IArmy` base subobject and installs the
   * `SimArmy` vtable on the complete object.
   */
  SimArmy::SimArmy() = default;

  /**
   * Lazily resolves and caches the reflected pointer type for `SimArmy*` by driving the startup registrar
   * `preregister_SimArmyPointerTypeStartup`.
   */
  gpg::RType* SimArmy::GetPointerType()
  {
    (void)StaticGetClass();

    gpg::RType* cached = sPointerType;
    if (!cached) {
      cached = gpg::preregister_SimArmyPointerTypeStartup();
      if (!cached) {
        cached = gpg::LookupRType(typeid(SimArmy*));
      }
      sPointerType = cached;
    }

    return cached;
  }

  void SimArmy::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    IArmy* const base = static_cast<IArmy*>(this);
    gpg::RType* type = IArmy::sType;
    if (!type) {
      type = gpg::LookupRType(typeid(IArmy));
      IArmy::sType = type;
    }

    gpg::RRef owner{};
    archive->Read(type, base, owner);
  }

  void SimArmy::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    const IArmy* const base = static_cast<const IArmy*>(this);
    gpg::RType* type = IArmy::sType;
    if (!type) {
      type = gpg::LookupRType(typeid(IArmy));
      IArmy::sType = type;
    }

    gpg::RRef owner{};
    archive->Write(type, base, owner);
  }

  IArmy::~IArmy() = default;

  SimArmy::~SimArmy() = default;
} // namespace moho

namespace moho
{
  struct SimArmySerializer : gpg::SerSaveLoadHelper<SimArmy>
  {};
} // namespace moho

namespace
{
  moho::SimArmySerializer gSimArmySerializer;
} // namespace
