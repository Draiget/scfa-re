// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/entity/CollisionBeamStartupRegistrations.h"
#include "legacy/math/X87Math.h"

#include <cmath>
#include <cstdint>
#include <typeinfo>

#include "gpg/core/containers/String.h"
#include "moho/console/CConCommand.h"
#include "moho/unit/tasks/CAcquireTargetTask.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace gpg
{
  void LoadAndBroadcastManyToOneListenerECollisionBeamEvent(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int version,
    gpg::RRef* ownerRef
  );

  void SaveUnownedRawPointerFromManyToOneListener_ECollisionBeamEventIntrusiveHeadLane1(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int version,
    gpg::RRef* ownerRef
  );
} // namespace gpg

namespace moho
{
  bool dbg_CollisionBeam = false;

  float gCollisionBeamConeCosine = 0.0f;
  float gCollisionBeamConeAxisScaleX = 0.0f;
  float gCollisionBeamConeSine = 0.0f;
  float gCollisionBeamConeAxisScaleY = 0.0f;

  // `ManyToOneBroadcaster_ECollisionBeamEvent::sType` and its listener twin are
  // `inline static` on the templates in moho/misc/ManyToOneBroadcaster.h now;
  // this file only registers and clears them.
} // namespace moho

namespace
{

  class RManyToOneBroadcasterCollisionBeamEventTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Builds `ManyToOneBroadcaster<ECollisionBeamEvent>` once and returns it.
     */
    [[nodiscard]] const char* GetName() const override
    {
      static const fa::string sName =
        gpg::STR_Printf("ManyToOneBroadcaster<%s>", gpg::RTypeOf<moho::ECollisionBeamEvent>()->GetName());
      return sName.c_str();
    }

    /**
     * Binds serializer load/save callback lanes and version metadata for `ManyToOneBroadcaster<ECollisionBeamEvent>`
     * reflection: `size_ = 8`, `version_ = 1`.
     */
    void Init() override
    {
      size_ = sizeof(moho::ManyToOneBroadcaster_ECollisionBeamEvent);
      version_ = 1;
      serLoadFunc_ = &gpg::LoadAndBroadcastManyToOneListenerECollisionBeamEvent;
      serSaveFunc_ = &gpg::SaveUnownedRawPointerFromManyToOneListener_ECollisionBeamEventIntrusiveHeadLane1;
    }
  };

  class RManyToOneListenerCollisionBeamEventTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Builds `ManyToOneListener<ECollisionBeamEvent>` once and returns it.
     */
    [[nodiscard]] const char* GetName() const override
    {
      static const fa::string sName =
        gpg::STR_Printf("ManyToOneListener<%s>", gpg::RTypeOf<moho::ECollisionBeamEvent>()->GetName());
      return sName.c_str();
    }

    void Init() override
    {
      size_ = sizeof(moho::ManyToOneListener_ECollisionBeamEvent);
      gpg::RType::Init();
      Finish();
    }
  };

  [[nodiscard]] gpg::REnumType* ConstructECollisionBeamEventTypeInfo()
  {
    static moho::ECollisionBeamEventTypeInfo sInstance;
    gpg::PreRegisterRType(typeid(moho::ECollisionBeamEvent), &sInstance);
    return &sInstance;
  }

  /**
   * Constructs/preregisters startup RTTI for
   * `ManyToOneBroadcaster<ECollisionBeamEvent>` and updates the lane `sType`.
   */
  [[nodiscard]] gpg::RType* ConstructManyToOneBroadcasterCollisionBeamEventTypeInfo()
  {
    static RManyToOneBroadcasterCollisionBeamEventTypeInfo sInstance;
    gpg::PreRegisterRType(typeid(moho::ManyToOneBroadcaster_ECollisionBeamEvent), &sInstance);
    moho::ManyToOneBroadcaster_ECollisionBeamEvent::sType = &sInstance;
    return &sInstance;
  }

  /**
   * Constructs/preregisters startup RTTI for
   * `ManyToOneListener<ECollisionBeamEvent>` and updates the lane `sType`.
   */
  [[nodiscard]] gpg::RType* ConstructManyToOneListenerCollisionBeamEventTypeInfo()
  {
    static RManyToOneListenerCollisionBeamEventTypeInfo sInstance;
    gpg::PreRegisterRType(typeid(moho::ManyToOneListener_ECollisionBeamEvent), &sInstance);
    moho::ManyToOneListener_ECollisionBeamEvent::sType = &sInstance;
    return &sInstance;
  }

  moho::TConVar<bool>
    gTConVar_dbg_CollisionBeam("dbg_CollisionBeam", "Draw collision beam debug stuff.", &moho::dbg_CollisionBeam);

} // namespace

namespace moho
{
  void initialize_CollisionBeamTrigConstants()
  {
    constexpr float kCollisionBeamConeHalfAngleRadians = 0.39269909f;
    const float sinValue = fa::sinf(kCollisionBeamConeHalfAngleRadians);
    gCollisionBeamConeCosine = fa::cosf(kCollisionBeamConeHalfAngleRadians);
    gCollisionBeamConeSine = sinValue;

    // Preserve original lane (`sinValue * 0.0f`) including signed-zero behavior.
    const float axisScale = sinValue * 0.0f;
    gCollisionBeamConeAxisScaleX = axisScale;
    gCollisionBeamConeAxisScaleY = axisScale;
  }

  ECollisionBeamEventTypeInfo::ECollisionBeamEventTypeInfo()
    : gpg::REnumType()
  {
    gpg::PreRegisterRType(typeid(ECollisionBeamEvent), this);
  }

  ECollisionBeamEventTypeInfo::~ECollisionBeamEventTypeInfo() = default;

  const char* ECollisionBeamEventTypeInfo::GetName() const
  {
    return "ECollisionBeamEvent";
  }

  void ECollisionBeamEventTypeInfo::Init()
  {
    size_ = sizeof(ECollisionBeamEvent);
    gpg::RType::Init();
    AddEnums(this);
    Finish();
  }

  void ECollisionBeamEventTypeInfo::AddEnums(
    gpg::REnumType* const typeInfo
  )
  {
    if (typeInfo == nullptr) {
      return;
    }

    typeInfo->mPrefix = "COLLISIONBEAMEVENT_";
    typeInfo->AddEnum(typeInfo->StripPrefix("COLLISIONBEAMEVENT_HitTarget"), CollisionBeamEvent_HitTarget);
    typeInfo->AddEnum(typeInfo->StripPrefix("COLLISIONBEAMEVENT_MissTarget"), CollisionBeamEvent_MissTarget);
    typeInfo->AddEnum(typeInfo->StripPrefix("COLLISIONBEAMEVENT_Irrelavent"), CollisionBeamEvent_Irrelavent);
  }

  void register_ECollisionBeamEventTypeInfo()
  {
    (void)ConstructECollisionBeamEventTypeInfo();
  }

  void register_ManyToOneBroadcaster_ECollisionBeamEvent_TypeInfo()
  {
    (void)ConstructManyToOneBroadcasterCollisionBeamEventTypeInfo();
  }

  void register_ManyToOneListener_ECollisionBeamEvent_TypeInfo()
  {
    (void)ConstructManyToOneListenerCollisionBeamEventTypeInfo();
  }
} // namespace moho

namespace gpg
{
  /**
   * The `serLoadFunc_` lane `RManyToOneBroadcasterCollisionBeamEventTypeInfo::Init` binds at +0x1C. Reads the archive's
   * tracked pointer back as a `ManyToOneListener<ECollisionBeamEvent>` and hands it to the broadcaster.
   */
  void LoadAndBroadcastManyToOneListenerECollisionBeamEvent(
    ReadArchive* const archive,
    void* objectPtr,
    const int version,
    RRef* const ownerRef
  )
  {
    auto* const broadcaster = static_cast<moho::ManyToOneBroadcaster<moho::ECollisionBeamEvent>*>(objectPtr);
    (void)version;

    moho::ManyToOneListener<moho::ECollisionBeamEvent>* listener = nullptr;
    (void)archive->ReadPointer(&listener, ownerRef);
    broadcaster->SetListener(listener);
  }
} // namespace gpg

namespace
{
  struct CollisionBeamStartupRegistrationsBootstrap
  {
    CollisionBeamStartupRegistrationsBootstrap()
    {
      moho::initialize_CollisionBeamTrigConstants();
      (void)moho::register_ECollisionBeamEventTypeInfo();
      (void)moho::register_ManyToOneBroadcaster_ECollisionBeamEvent_TypeInfo();
      (void)moho::register_ManyToOneListener_ECollisionBeamEvent_TypeInfo();
    }
  };

  [[maybe_unused]] CollisionBeamStartupRegistrationsBootstrap gCollisionBeamStartupRegistrationsBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_ECollisionBeamEventTypeInfo_f04c7b,
  moho::register_ECollisionBeamEventTypeInfo
)
GPG_PREREGISTER_INIT(
  register_ManyToOneBroadcaster_ECollisionBeamEvent_TypeInfo_f04c7b,
  moho::register_ManyToOneBroadcaster_ECollisionBeamEvent_TypeInfo
)
GPG_PREREGISTER_INIT(
  register_ManyToOneListener_ECollisionBeamEvent_TypeInfo_f04c7b,
  moho::register_ManyToOneListener_ECollisionBeamEvent_TypeInfo
)

GPG_PREREGISTER_INIT(
  ConstructECollisionBeamEventTypeInfo_f04c7b,
  ConstructECollisionBeamEventTypeInfo
)
GPG_PREREGISTER_INIT(
  ConstructManyToOneBroadcasterCollisionBeamEventTypeInfo_f04c7b,
  ConstructManyToOneBroadcasterCollisionBeamEventTypeInfo
)
GPG_PREREGISTER_INIT(
  ConstructManyToOneListenerCollisionBeamEventTypeInfo_f04c7b,
  ConstructManyToOneListenerCollisionBeamEventTypeInfo
)
