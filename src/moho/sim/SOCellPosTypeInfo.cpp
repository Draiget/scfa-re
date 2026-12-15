// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/SOCellPos.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{
  [[nodiscard]] moho::SOCellPosTypeInfo* AcquireSOCellPosTypeInfo()
  {
    static moho::SOCellPosTypeInfo sInstance;
    return &sInstance;
  }

} // namespace

namespace moho
{
  gpg::RType* SOCellPos::sType = nullptr;

  /**
   * Writes the canonical invalid cell-position sentinel (`x = z = 0x8000`).
   */
  [[nodiscard]] SOCellPos* InitializeInvalidSOCellPos(
    SOCellPos* const result
  ) noexcept
  {
    result->x = static_cast<std::int16_t>(0x8000);
    result->z = static_cast<std::int16_t>(0x8000);
    return result;
  }

  /**
   * Returns whether two cell-position lanes carry identical `(x, z)` values.
   */
  bool operator==(
    const SOCellPos& lhs,
    const SOCellPos& rhs
  ) noexcept
  {
    return lhs.x == rhs.x && lhs.z == rhs.z;
  }

  /**
   * Preregisters the `SOCellPos` RTTI descriptor with the reflection map.
   */
  SOCellPosTypeInfo::SOCellPosTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(SOCellPos), this);
  }

  /**
   * Releases the reflected field and base vector storage. The vtable-slot body
   * is identical to `gpg::RType`'s teardown and is cited there (Reflection.h).
   */
  SOCellPosTypeInfo::~SOCellPosTypeInfo() = default;

  /**
   * Returns the reflected type label for `SOCellPos`.
   */
  const char* SOCellPosTypeInfo::GetName() const
  {
    return "SOCellPos";
  }

  /**
   * Sets the reflected size and finalizes the type.
   */
  void SOCellPosTypeInfo::Init()
  {
    size_ = sizeof(SOCellPos);
    gpg::RType::Init();
    Finish();
  }

  void SOCellPos::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    archive->ReadShort(&x);
    archive->ReadShort(&z);
  }

  void SOCellPos::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    archive->WriteShort(x);
    archive->WriteShort(z);
  }

  /**
   * Lazily initializes one process-static invalid cell position
   * (`x = z = 0x8000`) and returns it by reference.
   */
  template <>
  const SOCellPos& Invalid<SOCellPos>()
  {
    static SOCellPos invalidCellPos{};
    static bool initialized = false;
    if (!initialized) {
      (void)InitializeInvalidSOCellPos(&invalidCellPos);
      initialized = true;
    }

    return invalidCellPos;
  }

  /**
   * Constructs the static `SOCellPosTypeInfo` instance, which preregisters it.
   */
  void register_SOCellPosTypeInfo()
  {
    (void)AcquireSOCellPosTypeInfo();
  }

} // namespace moho

namespace
{
  struct SOCellPosTypeInfoBootstrap
  {
    SOCellPosTypeInfoBootstrap()
    {
      (void)moho::register_SOCellPosTypeInfo();
    }
  };

  [[maybe_unused]] SOCellPosTypeInfoBootstrap gSOCellPosTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SOCellPosTypeInfo_9a89ee,
  moho::register_SOCellPosTypeInfo
)

namespace moho
{
  struct SOCellPosSerializer : gpg::SerSaveLoadHelper<SOCellPos>
  {};
} // namespace moho

namespace
{
  moho::SOCellPosSerializer gSOCellPosSerializer;
} // namespace
