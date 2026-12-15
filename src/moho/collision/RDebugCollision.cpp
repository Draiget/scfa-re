// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "gpg/core/reflection/Reflection.h"
#include "RDebugCollision.h"

#include <new>
#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "moho/entity/Entity.h"
#include "moho/collision/CColPrimitiveBase.h"
#include "moho/entity/EntityDb.h"
#include "moho/sim/Sim.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{

  template <typename TObject>
  [[nodiscard]] gpg::RRef MakeStaticRef(
    TObject* object,
    gpg::RType* staticType
  )
  {
    gpg::RRef out{};
    out.mObj = object;
    out.mType = staticType;
    return out;
  }

  [[nodiscard]] gpg::RRef CreateRDebugCollisionRefOwned()
  {
    return MakeStaticRef(new moho::RDebugCollision(), gpg::RTypeOf<moho::RDebugCollision>());
  }

  void DeleteRDebugCollisionOwned(
    void* object
  )
  {
    delete static_cast<moho::RDebugCollision*>(object);
  }

  [[nodiscard]] gpg::RRef ConstructRDebugCollisionRefInPlace(
    void* objectStorage
  )
  {
    auto* const object = static_cast<moho::RDebugCollision*>(objectStorage);
    if (object) {
      new (object) moho::RDebugCollision();
    }
    return MakeStaticRef(object, gpg::RTypeOf<moho::RDebugCollision>());
  }

  void DestroyRDebugCollisionInPlace(
    void* object
  )
  {
    auto* const overlay = static_cast<moho::RDebugCollision*>(object);
    if (overlay) {
      overlay->~RDebugCollision();
    }
  }

  /**
   * Registers one debug-overlay descriptor pair for collision box rendering.
   */
  void RegisterRDebugCollisionOverlayClass(
    moho::RDebugOverlayClass* const typeInfo
  )
  {
    typeInfo->RegisterOverlayClass("Display collision boxes for all units", "Collision");
  }

  [[nodiscard]] moho::RDebugCollisionTypeInfo& GetRDebugCollisionTypeInfo()
  {
    static moho::RDebugCollisionTypeInfo sInstance;
    return sInstance;
  }
} // namespace

namespace moho
{
  gpg::RType* RDebugCollision::sType = nullptr;

  /**
   * Initializes the collision-overlay vtable lane and inherited intrusive
   * debug-overlay links.
   */
  RDebugCollision::RDebugCollision() = default;

  gpg::RType* RDebugCollision::GetClass() const
  {
    return gpg::RTypeOf<moho::RDebugCollision>();
  }

  gpg::RRef RDebugCollision::GetDerivedObjectRef()
  {
    return MakeStaticRef(this, GetClass());
  }

  RDebugCollision::~RDebugCollision() = default;

  /**
   * Draws every entity's collision primitive on the sim's debug canvas in red: walks `mEntityDB->mAllUnits` (head at
   * +0x04, value at node +0x10).
   */
  void RDebugCollision::Tick(
    Sim* const sim
  )
  {
    constexpr std::uint32_t kCollisionColour = 0xFF0000FFu;

    CDebugCanvas* const canvas = sim->GetDebugCanvas();
    for (const auto& [entityId, entity] : sim->mEntityDB->mAllUnits) {
      CColPrimitiveBase* const extents = entity->CollisionExtents;
      if (extents == nullptr) {
        continue;
      }

      if (const moho::math::Box3f* const box = extents->GetBox(); box != nullptr) {
        if (IsValidVector3f(box->Center)) {
          canvas->AddWireBox(*box, kCollisionColour);
        }
      } else if (const moho::math::Sphere3f* const sphere = extents->GetSphere(); sphere != nullptr) {
        if (IsValidVector3f(sphere->Center)) {
          canvas->AddWireSphere(
            sphere->Center, moho::math::Vector3f{0.0f, 1.0f, 0.0f}, sphere->Radius, kCollisionColour
          );
        }
      }
    }
  }

  RDebugCollisionTypeInfo::RDebugCollisionTypeInfo()
    : RDebugOverlayClass()
  {
    gpg::PreRegisterRType(typeid(RDebugCollision), this);
  }

  RDebugCollisionTypeInfo::~RDebugCollisionTypeInfo() = default;

  const char* RDebugCollisionTypeInfo::GetName() const
  {
    return "RDebugCollision";
  }

  /**
   * Registers `RDebugOverlay` as this type's reflected base at offset 0.
   */
  void RDebugCollisionTypeInfo::AddBase_RDebugOverlay(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddBaseIfPresent(typeInfo, gpg::RTypeOf<moho::RDebugOverlay>(), 0);
  }

  void RDebugCollisionTypeInfo::Init()
  {
    size_ = sizeof(RDebugCollision);
    newRefFunc_ = &CreateRDebugCollisionRefOwned;
    deleteFunc_ = &DeleteRDebugCollisionOwned;
    ctorRefFunc_ = &ConstructRDebugCollisionRefInPlace;
    dtrFunc_ = &DestroyRDebugCollisionInPlace;
    AddBase_RDebugOverlay(this);
    gpg::RType::Init();
    RegisterRDebugCollisionOverlayClass(this);
    Finish();
  }

  /**
   * Forces startup construction/preregistration for `RDebugCollision` RTTI.
   */
  void register_RDebugCollisionTypeInfo()
  {
    (void)GetRDebugCollisionTypeInfo();
  }
} // namespace moho

namespace
{
  struct RDebugCollisionStartupBootstrap
  {
    RDebugCollisionStartupBootstrap()
    {
      moho::register_RDebugCollisionTypeInfo();
    }
  };

  [[maybe_unused]] RDebugCollisionStartupBootstrap gRDebugCollisionStartupBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_RDebugCollisionTypeInfo_bd3f9a,
  moho::register_RDebugCollisionTypeInfo
)
