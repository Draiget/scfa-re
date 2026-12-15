// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/path/SNavGoal.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/utils/Global.h"
#include "moho/entity/Entity.h"
#include "moho/sim/SOCellPos.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  [[nodiscard]] moho::SNavGoalTypeInfo* AcquireSNavGoalTypeInfo()
  {
    static moho::SNavGoalTypeInfo sInstance;
    return &sInstance;
  }

  moho::SNavGoalSerializer gSNavGoalSerializer;

} // namespace

namespace moho
{
  gpg::RType* SNavGoal::sType = nullptr;

  /**
   * Builds a one-cell goal rectangle from one cell coordinate and clears the
   * secondary rectangle/layer payload.
   */
  SNavGoal::SNavGoal(
    const SOCellPos cellPos
  ) noexcept
  {
    mPos1.x0 = cellPos.x;
    mPos1.z0 = cellPos.z;
    mPos1.x1 = cellPos.x + 1;
    mPos1.z1 = cellPos.z + 1;

    mPos2.x0 = 0;
    mPos2.z0 = 0;
    mPos2.x1 = 0;
    mPos2.z1 = 0;
    mLayer = LAYER_None;
  }

  /**
   * Loads the first rectangle, secondary rectangle, and layer payload in
   * exact binary archive order.
   */
  void SNavGoal::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    const gpg::RRef ownerRef{};

    archive->Read(gpg::RTypeOf<gpg::Rect2i>(), &mPos1, ownerRef);
    archive->Read(gpg::RTypeOf<gpg::Rect2i>(), &mPos2, ownerRef);
    archive->Read(gpg::RTypeOf<moho::ELayer>(), &mLayer, ownerRef);
  }

  /**
   * Stores the first rectangle, secondary rectangle, and layer payload in
   * exact binary archive order.
   */
  void SNavGoal::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    const gpg::RRef ownerRef{};

    archive->Write(gpg::RTypeOf<gpg::Rect2i>(), &mPos1, ownerRef);
    archive->Write(gpg::RTypeOf<gpg::Rect2i>(), &mPos2, ownerRef);
    archive->Write(gpg::RTypeOf<moho::ELayer>(), &mLayer, ownerRef);
  }

  /**
   * Preregisters the `SNavGoal` RTTI descriptor with the reflection map.
   */
  SNavGoalTypeInfo::SNavGoalTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(SNavGoal), this);
  }

  /**
   * Releases the reflected field and base vector storage.
   */
  SNavGoalTypeInfo::~SNavGoalTypeInfo() = default;

  /**
   * Returns the reflected type label for `SNavGoal`.
   */
  const char* SNavGoalTypeInfo::GetName() const
  {
    return "SNavGoal";
  }

  /**
   * Sets the reflected size and finalizes the type.
   */
  void SNavGoalTypeInfo::Init()
  {
    size_ = sizeof(SNavGoal);
    gpg::RType::Init();
    Finish();
  }

  /**
   * Constructs the static `SNavGoalTypeInfo` instance, which preregisters it.
   */
  void register_SNavGoalTypeInfo()
  {
    (void)AcquireSNavGoalTypeInfo();
  }

  /**
   * Forces this translation unit's global `SNavGoalSerializer` instance to link into the reflection bootstrap sequence.
   */
  void register_SNavGoalSerializer()
  {
    (void)gSNavGoalSerializer;
  }
} // namespace moho

namespace
{
  struct SNavGoalBootstrap
  {
    SNavGoalBootstrap()
    {
      moho::register_SNavGoalTypeInfo();
      moho::register_SNavGoalSerializer();
    }
  };

  [[maybe_unused]] SNavGoalBootstrap gSNavGoalBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SNavGoalTypeInfo_cc117b,
  moho::register_SNavGoalTypeInfo
)
