// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/collision/CColPrimitiveSphere3f.h"

#include <cstdlib>
#include <limits>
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

namespace moho::math
{
  template <>
  void Sphere3<float>::MemberDeserialize(
    gpg::ReadArchive* archive
  )
  {
    gpg::RType* const vector3Type = gpg::RTypeOf<moho::math::Vector3<float>>();
    gpg::RRef ownerRef{};
    archive->Read(vector3Type, &Center, ownerRef);
    archive->ReadFloat(&Radius);
  }

  template <>
  void Sphere3<float>::MemberSerialize(
    gpg::WriteArchive* archive
  ) const
  {
    gpg::RType* const vector3Type = gpg::RTypeOf<moho::math::Vector3<float>>();
    gpg::RRef ownerRef{};
    archive->Write(vector3Type, &Center, ownerRef);
    archive->WriteFloat(Radius);
  }
} // namespace moho::math

namespace moho
{
  template <>
  const moho::math::Sphere3f& Invalid<moho::math::Sphere3f>()
  {
    static bool initialized = false;
    static moho::math::Sphere3f invalid{};

    if (!initialized) {
      const float nanValue = gpg::NaN;
      invalid.Center = moho::math::Vector3<float>{nanValue, nanValue, nanValue};
      invalid.Radius = nanValue;
      initialized = true;
    }

    return invalid;
  }
} // namespace moho

namespace
{
  [[nodiscard]] gpg::RRef MakeDColPrimSphereRef(
    moho::CColPrimitive<moho::math::Sphere3f>* object
  )
  {
    gpg::RRef ref{};
    ref.mObj = object;
    ref.mType = gpg::RTypeOf<moho::CColPrimitive<moho::math::Sphere3f>>();
    return ref;
  }

} // namespace

namespace moho
{
  DColPrimSphereTypeInfo::~DColPrimSphereTypeInfo() = default;

  const char* DColPrimSphereTypeInfo::GetName() const
  {
    return "DColPrimSphere";
  }

  /**
   * Registers `CColPrimitiveBase` as this type's reflected base at offset 0 -
   * the primitive derives from it singly.
   */
  void DColPrimSphereTypeInfo::AddBase_CColPrimitiveBase(
    gpg::RType* const typeInfo
  )
  {
    GPG_ASSERT(typeInfo != nullptr);
    GPG_ASSERT(!typeInfo->initFinished_);

    gpg::AddReflectedBaseType(typeInfo, gpg::RTypeOf<moho::CColPrimitiveBase>());
  }

  void DColPrimSphereTypeInfo::Init()
  {
    size_ = sizeof(CColPrimitive<moho::math::Sphere3f>);
    gpg::RType::Init();
    AddBase_CColPrimitiveBase(this);
    Finish();
  }

  /**
   * Constructs/preregisters the startup-owned `DColPrimSphereTypeInfo`
   * instance for `typeid(CColPrimitive<moho::math::Sphere3f>)`.
   */
  [[nodiscard]] gpg::RType* preregister_DColPrimSphereTypeInfo()
  {
    static DColPrimSphereTypeInfo sInstance;
    gpg::PreRegisterRType(typeid(CColPrimitive<moho::math::Sphere3f>), &sInstance);
    return &sInstance;
  }

  /**
   * Installs the startup-owned `DColPrimSphereTypeInfo` instance.
   */
  void register_DColPrimSphereTypeInfo()
  {
    (void)preregister_DColPrimSphereTypeInfo();
  }
} // namespace moho

namespace
{
  struct DColPrimSphereTypeInfoBootstrap
  {
    DColPrimSphereTypeInfoBootstrap()
    {
      (void)moho::register_DColPrimSphereTypeInfo();
    }
  };

  [[maybe_unused]] DColPrimSphereTypeInfoBootstrap gDColPrimSphereTypeInfoBootstrap;

} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_DColPrimSphereTypeInfo_2459d0,
  moho::register_DColPrimSphereTypeInfo
)
GPG_PREREGISTER_INIT(
  preregister_DColPrimSphereTypeInfo_2459d0,
  moho::preregister_DColPrimSphereTypeInfo
)

namespace moho
{
  void CColPrimitive<moho::math::Sphere3f>::MemberConstruct(
    gpg::ReadArchive& archive,
    const int,
    const gpg::RRef&,
    gpg::SerConstructResult& result
  )
  {
    moho::math::Sphere3f shape{};
    moho::math::Vector3f localCenter{};
    const gpg::RRef ownerRef{};

    archive.Read(gpg::RTypeOf<moho::math::Sphere3f>(), &shape, ownerRef);
    archive.Read(gpg::RTypeOf<moho::math::Vector3f>(), &localCenter, ownerRef);

    auto* object = new CColPrimitive<moho::math::Sphere3f>(localCenter, shape.Radius);
    if (object != nullptr) {
      object->mShape.Center = shape.Center;
      object->mShape.Radius = shape.Radius;
      object->mLocalCenter = localCenter;
    }

    result.SetUnowned(MakeDColPrimSphereRef(object), 0u);
  }

  void CColPrimitive<moho::math::Sphere3f>::MemberSaveConstructArgs(
    gpg::WriteArchive& archive,
    const int,
    const gpg::RRef&,
    gpg::SerSaveConstructArgsResult& result
  )
  {
    moho::math::Vector3f center{};
    gpg::RRef shapeOwnerRef{};
    archive.Write(gpg::RTypeOf<moho::math::Sphere3f>(), GetSphere(), shapeOwnerRef);

    gpg::RRef centerOwnerRef{};
    archive.Write(gpg::RTypeOf<moho::math::Vector3f>(), GetCenter(&center), centerOwnerRef);
    result.SetUnowned(0u);
  }

  /**
   * `gpg::SerSaveConstructHelper<CColPrimitive<moho::math::Sphere3f>>`.
   */
  struct DColPrimSphereSaveConstruct : gpg::SerSaveConstructHelper<CColPrimitive<moho::math::Sphere3f>>
  {};

  /**
   * `gpg::SerConstructHelper<CColPrimitive<moho::math::Sphere3f>>`.
   */
  struct DColPrimSphereConstruct : gpg::SerConstructHelper<CColPrimitive<moho::math::Sphere3f>>
  {};
} // namespace moho

namespace
{
  moho::DColPrimSphereSaveConstruct gDColPrimSphereSaveConstruct;

  moho::DColPrimSphereConstruct gDColPrimSphereConstruct;
} // namespace

namespace moho
{
  /**
   * `gpg::SerSaveLoadHelper<moho::math::Sphere3f>`.
   */
  struct Sphere3fSerializer : gpg::SerSaveLoadHelper<moho::math::Sphere3f>
  {};
} // namespace moho

namespace
{
  moho::Sphere3fSerializer gSphere3fSerializer;
} // namespace

namespace moho
{
  /**
   * `gpg::SerSaveLoadHelper<CColPrimitive<moho::math::Sphere3f>>`.
   */
  struct DColPrimSphereSerializer : gpg::SerSaveLoadHelper<CColPrimitive<moho::math::Sphere3f>>
  {};
} // namespace moho

namespace
{
  moho::DColPrimSphereSerializer gDColPrimSphereSerializer;
} // namespace
