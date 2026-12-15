// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/entity/MotorReflection.h"

#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  moho::MotorSerializer gMotorSerializer;

  [[nodiscard]] moho::MotorTypeInfo& GetMotorTypeInfo()
  {
    static moho::MotorTypeInfo sInstance;
    return sInstance;
  }

} // namespace

namespace moho
{
  gpg::RType* Motor::sType = nullptr;

  MotorTypeInfo::MotorTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(Motor), this);
  }

  /**
   * Releases reflected base/field vectors through the `gpg::RType` base.
   */
  MotorTypeInfo::~MotorTypeInfo() = default;

  const char* MotorTypeInfo::GetName() const
  {
    return "Motor";
  }

  void MotorTypeInfo::Init()
  {
    size_ = sizeof(Motor);
    gpg::RType::Init();
    Finish();
  }

  void register_MotorTypeInfo()
  {
    (void)GetMotorTypeInfo();
  }

  /**
   * Forces this translation unit's global `MotorSerializer` instance to link into the reflection bootstrap sequence.
   */
  void register_MotorSerializer()
  {
    (void)gMotorSerializer;
  }
} // namespace moho

namespace
{
  struct MotorReflectionBootstrap
  {
    MotorReflectionBootstrap()
    {
      moho::register_MotorTypeInfo();
      moho::register_MotorSerializer();
    }
  };

  [[maybe_unused]] MotorReflectionBootstrap gMotorReflectionBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_MotorTypeInfo_5e60b9,
  moho::register_MotorTypeInfo
)
