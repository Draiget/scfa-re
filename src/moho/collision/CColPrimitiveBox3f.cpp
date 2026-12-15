// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/collision/CColPrimitiveBox3f.h"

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
  moho::Box3fTypeInfo gBox3fTypeInfo;

  struct Box3fTypeInfoBootstrap
  {
    Box3fTypeInfoBootstrap()
    {
      moho::register_Box3fTypeInfo();
    }
  };

  Box3fTypeInfoBootstrap gBox3fTypeInfoBootstrap;

} // namespace

namespace moho::math
{
  template <>
  void Box3<float>::MemberDeserialize(
    gpg::ReadArchive* archive
  )
  {
    gpg::RType* const vector3Type = gpg::RTypeOf<moho::math::Vector3<float>>();

    gpg::RRef ownerRef{};
    archive->Read(vector3Type, &Center, ownerRef);

    gpg::RRef axis0OwnerRef{};
    archive->Read(vector3Type, &Axis[0], axis0OwnerRef);

    gpg::RRef axis1OwnerRef{};
    archive->Read(vector3Type, &Axis[1], axis1OwnerRef);

    gpg::RRef axis2OwnerRef{};
    archive->Read(vector3Type, &Axis[2], axis2OwnerRef);

    archive->ReadFloat(&Extent[0]);
    archive->ReadFloat(&Extent[1]);
    archive->ReadFloat(&Extent[2]);
  }

  template <>
  void Box3<float>::MemberSerialize(
    gpg::WriteArchive* archive
  ) const
  {
    gpg::RType* const vector3Type = gpg::RTypeOf<moho::math::Vector3<float>>();

    gpg::RRef ownerRef{};
    archive->Write(vector3Type, &Center, ownerRef);

    gpg::RRef axis0OwnerRef{};
    archive->Write(vector3Type, &Axis[0], axis0OwnerRef);

    gpg::RRef axis1OwnerRef{};
    archive->Write(vector3Type, &Axis[1], axis1OwnerRef);

    gpg::RRef axis2OwnerRef{};
    archive->Write(vector3Type, &Axis[2], axis2OwnerRef);

    archive->WriteFloat(Extent[0]);
    archive->WriteFloat(Extent[1]);
    archive->WriteFloat(Extent[2]);
  }
} // namespace moho::math

namespace moho
{
  Box3fTypeInfo::Box3fTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(moho::math::Box3<float>), this);
  }

  Box3fTypeInfo::~Box3fTypeInfo() = default;

  const char* Box3fTypeInfo::GetName() const
  {
    return "Box3f";
  }

  void Box3fTypeInfo::Init()
  {
    size_ = sizeof(moho::math::Box3f);
    gpg::RType::Init();
    Finish();
  }

  /**
   * Touches startup-owned Box3f typeinfo storage so process-lifetime static
   * teardown is retained by CRT registration.
   */
  void register_Box3fTypeInfo()
  {
    (void)gBox3fTypeInfo;
  }

  template <>
  const moho::math::Box3f& Invalid<moho::math::Box3f>()
  {
    static bool initialized = false;
    static moho::math::Box3f invalid{};

    if (!initialized) {
      const float nanValue = gpg::NaN;
      const moho::math::Vector3<float> invalidVector{nanValue, nanValue, nanValue};
      invalid =
        moho::math::Box3f(invalidVector, invalidVector, invalidVector, invalidVector, nanValue, nanValue, nanValue);
      initialized = true;
    }

    return invalid;
  }
} // namespace moho

namespace
{
  [[nodiscard]] gpg::RRef MakeDColPrimBoxRef(
    moho::CColPrimitive<moho::math::Box3f>* object
  )
  {
    gpg::RRef ref{};
    ref.mObj = object;
    ref.mType = gpg::RTypeOf<moho::CColPrimitive<moho::math::Box3f>>();
    return ref;
  }

} // namespace

namespace moho
{
  DColPrimBoxTypeInfo::DColPrimBoxTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CColPrimitive<moho::math::Box3f>), this);
  }

  DColPrimBoxTypeInfo::~DColPrimBoxTypeInfo() = default;

  const char* DColPrimBoxTypeInfo::GetName() const
  {
    return "DColPrimBox";
  }

  /**
   * Registers `CColPrimitiveBase` as this type's reflected base at offset 0 -
   * the primitive derives from it singly.
   */
  void DColPrimBoxTypeInfo::AddBase_CColPrimitiveBase(
    gpg::RType* const typeInfo
  )
  {
    GPG_ASSERT(typeInfo != nullptr);
    GPG_ASSERT(!typeInfo->initFinished_);

    gpg::AddReflectedBaseType(typeInfo, gpg::RTypeOf<moho::CColPrimitiveBase>());
  }

  void DColPrimBoxTypeInfo::Init()
  {
    size_ = sizeof(CColPrimitive<moho::math::Box3f>);
    gpg::RType::Init();
    AddBase_CColPrimitiveBase(this);
    Finish();
  }

  /**
   * Installs the startup-owned `DColPrimBoxTypeInfo` instance.
   */
  void register_DColPrimBoxTypeInfo()
  {
    static DColPrimBoxTypeInfo sInstance;
    (void)sInstance;
  }
} // namespace moho

namespace
{
  struct DColPrimBoxTypeInfoBootstrap
  {
    DColPrimBoxTypeInfoBootstrap()
    {
      (void)moho::register_DColPrimBoxTypeInfo();
    }
  };

  [[maybe_unused]] DColPrimBoxTypeInfoBootstrap gDColPrimBoxTypeInfoBootstrap;

} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_Box3fTypeInfo_88284f,
  moho::register_Box3fTypeInfo
)
GPG_PREREGISTER_INIT(
  register_DColPrimBoxTypeInfo_88284f,
  moho::register_DColPrimBoxTypeInfo
)

namespace moho
{
  void CColPrimitive<moho::math::Box3f>::MemberConstruct(
    gpg::ReadArchive& archive,
    const int,
    const gpg::RRef&,
    gpg::SerConstructResult& result
  )
  {
    moho::math::Box3f shape{};
    moho::math::Vector3f localCenter{};
    const gpg::RRef ownerRef{};

    archive.Read(gpg::RTypeOf<moho::math::Box3f>(), &shape, ownerRef);
    archive.Read(gpg::RTypeOf<moho::math::Vector3f>(), &localCenter, ownerRef);

    auto* object = new CColPrimitive<moho::math::Box3f>(shape);
    if (object != nullptr) {
      object->mLocalCenter = localCenter;
    }

    result.SetUnowned(MakeDColPrimBoxRef(object), 0u);
  }

  void CColPrimitive<moho::math::Box3f>::MemberSaveConstructArgs(
    gpg::WriteArchive& archive,
    const int,
    const gpg::RRef&,
    gpg::SerSaveConstructArgsResult& result
  )
  {
    moho::math::Vector3f center{};
    gpg::RRef shapeOwnerRef{};
    archive.Write(gpg::RTypeOf<moho::math::Box3f>(), GetBox(), shapeOwnerRef);

    gpg::RRef centerOwnerRef{};
    archive.Write(gpg::RTypeOf<moho::math::Vector3f>(), GetCenter(&center), centerOwnerRef);
    result.SetUnowned(0u);
  }

  /**
   * `gpg::SerSaveConstructHelper<CColPrimitive<moho::math::Box3f>>`.
   */
  struct DColPrimBoxSaveConstruct : gpg::SerSaveConstructHelper<CColPrimitive<moho::math::Box3f>>
  {};

  /**
   * `gpg::SerConstructHelper<CColPrimitive<moho::math::Box3f>>`.
   */
  struct DColPrimBoxConstruct : gpg::SerConstructHelper<CColPrimitive<moho::math::Box3f>>
  {};
} // namespace moho

namespace
{
  moho::DColPrimBoxSaveConstruct gDColPrimBoxSaveConstruct;

  moho::DColPrimBoxConstruct gDColPrimBoxConstruct;
} // namespace

namespace moho
{
  /**
   * `gpg::SerSaveLoadHelper<moho::math::Box3f>`.
   */
  struct Box3fSerializer : gpg::SerSaveLoadHelper<moho::math::Box3f>
  {};
} // namespace moho

namespace
{
  moho::Box3fSerializer gBox3fSerializer;
} // namespace

namespace moho
{
  /**
   * `gpg::SerSaveLoadHelper<CColPrimitive<moho::math::Box3f>>`.
   */
  struct DColPrimBoxSerializer : gpg::SerSaveLoadHelper<CColPrimitive<moho::math::Box3f>>
  {};
} // namespace moho

namespace
{
  moho::DColPrimBoxSerializer gDColPrimBoxSerializer;
} // namespace
