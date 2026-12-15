// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/containers/SCoordsVec2.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/utils/Global.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{

} // namespace

namespace moho
{
  gpg::RType* SCoordsVec2::sType = nullptr;

  /**
   * Preregisters the `SCoordsVec2` RTTI descriptor with the reflection map.
   */
  SCoordsVec2TypeInfo::SCoordsVec2TypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(SCoordsVec2), this);
  }

  /**
   * Releases the reflected field and base vector storage.
   */
  SCoordsVec2TypeInfo::~SCoordsVec2TypeInfo() = default;

  /**
   * Returns the reflected type label for `SCoordsVec2`.
   */
  const char* SCoordsVec2TypeInfo::GetName() const
  {
    return "SCoordsVec2";
  }

  /**
   * Sets the reflected size and finalizes the type.
   */
  void SCoordsVec2TypeInfo::Init()
  {
    size_ = sizeof(SCoordsVec2);
    gpg::RType::Init();
    Finish();
  }

  void SCoordsVec2::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    archive->ReadFloat(&x);
    archive->ReadFloat(&z);
  }

  void SCoordsVec2::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    archive->WriteFloat(x);
    archive->WriteFloat(z);
  }

  /**
   * Constructs the static `SCoordsVec2TypeInfo` instance.
   */
  void register_SCoordsVec2TypeInfo()
  {
    static SCoordsVec2TypeInfo sInstance;
  }
} // namespace moho

namespace
{
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SCoordsVec2TypeInfo_ae87f1,
  moho::register_SCoordsVec2TypeInfo
)

namespace moho
{
  struct SCoordsVec2Serializer : gpg::SerSaveLoadHelper<SCoordsVec2>
  {};
} // namespace moho

namespace
{
  moho::SCoordsVec2Serializer gSCoordsVec2Serializer;
} // namespace
