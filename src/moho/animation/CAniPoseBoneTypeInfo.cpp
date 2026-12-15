// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/animation/CAniPoseBoneTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using CAniPoseBoneTypeInfo = moho::CAniPoseBoneTypeInfo;
  using FastVectorCAniPoseBoneType = gpg::RFastVectorType<moho::CAniPoseBone>;

  [[nodiscard]] CAniPoseBoneTypeInfo* AcquireCAniPoseBoneTypeInfo()
  {
    static CAniPoseBoneTypeInfo sInstance;
    return &sInstance;
  }

  [[nodiscard]] FastVectorCAniPoseBoneType* AcquireFastVectorCAniPoseBoneType()
  {
    static FastVectorCAniPoseBoneType sInstance;
    return &sInstance;
  }

  [[nodiscard]] moho::CAniPoseBone MakeDefaultCAniPoseBone()
  {
    moho::CAniPoseBone fill{};
    fill.mCompositeTransform.orient_.w = 1.0f;
    fill.mCompositeTransform.orient_.x = 0.0f;
    fill.mCompositeTransform.orient_.y = 0.0f;
    fill.mCompositeTransform.orient_.z = 0.0f;
    fill.mCompositeTransform.pos_.x = 0.0f;
    fill.mCompositeTransform.pos_.y = 0.0f;
    fill.mCompositeTransform.pos_.z = 0.0f;
    fill.mCompositeDirty = 0u;
    fill.mCompositeIsLocal = 0u;

    fill.mLocalTransform.orient_.w = 1.0f;
    fill.mLocalTransform.orient_.x = 0.0f;
    fill.mLocalTransform.orient_.y = 0.0f;
    fill.mLocalTransform.orient_.z = 0.0f;
    fill.mLocalTransform.pos_.x = 0.0f;
    fill.mLocalTransform.pos_.y = 0.0f;
    fill.mLocalTransform.pos_.z = 0.0f;
    fill.mIdx = 0;
    fill.mPose = nullptr;
    fill.mParent = nullptr;
    fill.mVisible = 0u;
    fill.mSkipNextInterp = 0u;
    return fill;
  }

  /**
   * Deserializes one `fastvector<CAniPoseBone>` count and element payload lanes.
   */
  void LoadFastVectorCAniPoseBone(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const ownerRef
  )
  {
    if (!archive || objectPtr == 0) {
      return;
    }

    unsigned int count = 0;
    archive->ReadUInt(&count);

    // The array's own resize: on x64 an array of 11 bones is a block of SimBlockLane's size, freed as one.
    auto& vec = *static_cast<moho::CAniPoseBoneArray*>(objectPtr);
    const moho::CAniPoseBone fill = MakeDefaultCAniPoseBone();
    vec.resize(static_cast<std::size_t>(count), fill);

    gpg::RType* const elementType = gpg::RTypeOf<moho::CAniPoseBone>();
    if (!elementType) {
      return;
    }

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      archive->Read(elementType, &vec[i], owner);
    }
  }

  /**
   * Serializes one `fastvector<CAniPoseBone>` count and element payload lanes.
   */
  void SaveFastVectorCAniPoseBone(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const ownerRef
  )
  {
    if (!archive || objectPtr == 0) {
      return;
    }

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::CAniPoseBone>*>(objectPtr);
    const unsigned int count = static_cast<unsigned int>(vec.size());
    archive->WriteUInt(count);

    gpg::RType* const elementType = gpg::RTypeOf<moho::CAniPoseBone>();
    if (!elementType) {
      return;
    }

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      archive->Write(elementType, &vec[i], owner);
    }
  }

  struct CAniPoseBoneReflectionBootstrap
  {
    CAniPoseBoneReflectionBootstrap()
    {
      moho::register_CAniPoseBoneTypeInfo();
      moho::register_FastVectorCAniPoseBoneType();
    }
  };

  CAniPoseBoneReflectionBootstrap gCAniPoseBoneReflectionBootstrap;
} // namespace

namespace moho
{
  CAniPoseBoneTypeInfo::~CAniPoseBoneTypeInfo() = default;

  const char* CAniPoseBoneTypeInfo::GetName() const
  {
    return "CAniPoseBone";
  }

  void CAniPoseBoneTypeInfo::Init()
  {
    size_ = sizeof(CAniPoseBone);
    gpg::RType::Init();
    Finish();
  }

  gpg::RType* preregister_CAniPoseBoneTypeInfo()
  {
    CAniPoseBoneTypeInfo* const typeInfo = AcquireCAniPoseBoneTypeInfo();
    gpg::PreRegisterRType(typeid(CAniPoseBone), typeInfo);
    return typeInfo;
  }

  void register_CAniPoseBoneTypeInfo()
  {
    (void)preregister_CAniPoseBoneTypeInfo();
  }

  gpg::RType* preregister_FastVectorCAniPoseBoneType()
  {
    FastVectorCAniPoseBoneType* const typeInfo = AcquireFastVectorCAniPoseBoneType();
    gpg::PreRegisterRType(typeid(gpg::fastvector<CAniPoseBone>), typeInfo);
    return typeInfo;
  }

  void register_FastVectorCAniPoseBoneType()
  {
    (void)preregister_FastVectorCAniPoseBoneType();
  }
} // namespace moho

namespace gpg
{
  RFastVectorType<moho::CAniPoseBone>::~RFastVectorType() = default;

  /**
   * Builds `fastvector<CAniPoseBone>` once and returns it.
   */
  const char* RFastVectorType<moho::CAniPoseBone>::GetName() const
  {
    static const fa::string sName = gpg::STR_Printf("fastvector<%s>", gpg::RTypeOf<moho::CAniPoseBone>()->GetName());
    return sName.c_str();
  }

  fa::string RFastVectorType<moho::CAniPoseBone>::GetLexical(
    const gpg::RRef& ref
  ) const
  {
    const fa::string base = gpg::RType::GetLexical(ref);
    return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
  }

  const gpg::RIndexed* RFastVectorType<moho::CAniPoseBone>::IsIndexed() const
  {
    return this;
  }

  void RFastVectorType<moho::CAniPoseBone>::Init()
  {
    SCFA_LAYOUT_ASSERT(
      sizeof(gpg::core::FastVectorInline<moho::CAniPoseBone>) == 0x10,
      "gpg::core::FastVectorInline<moho::CAniPoseBone> is 0x10 bytes on x86"
    );
    size_ = sizeof(gpg::core::FastVectorInline<moho::CAniPoseBone>);
    version_ = 1;
    serLoadFunc_ = &LoadFastVectorCAniPoseBone;
    serSaveFunc_ = &SaveFastVectorCAniPoseBone;
  }

  gpg::RRef RFastVectorType<moho::CAniPoseBone>::SubscriptIndex(
    void* const obj,
    const int ind
  ) const
  {
    gpg::RRef out{};
    out.mObj = nullptr;
    out.mType = gpg::RTypeOf<moho::CAniPoseBone>();

    if (!obj || ind < 0) {
      return out;
    }

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::CAniPoseBone>*>(obj);
    if (vec.Data() == nullptr || static_cast<std::size_t>(ind) >= GetCount(obj)) {
      return out;
    }

    out = gpg::MakeRRef<moho::CAniPoseBone>(&vec[ind]);
    return out;
  }

  size_t RFastVectorType<moho::CAniPoseBone>::GetCount(
    void* const obj
  ) const
  {
    if (!obj) {
      return 0u;
    }

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::CAniPoseBone>*>(obj);
    if (vec.Data() == nullptr) {
      return 0u;
    }
    return static_cast<size_t>(vec.size());
  }

  void RFastVectorType<moho::CAniPoseBone>::SetCount(
    void* const obj,
    const int count
  ) const
  {
    if (!obj || count < 0) {
      return;
    }

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::CAniPoseBone>*>(obj);
    const moho::CAniPoseBone fill = MakeDefaultCAniPoseBone();
    vec.resize(static_cast<std::size_t>(count), fill);
  }
} // namespace gpg

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_CAniPoseBoneTypeInfo_af44d4,
  moho::preregister_CAniPoseBoneTypeInfo
)
GPG_PREREGISTER_INIT(
  preregister_FastVectorCAniPoseBoneType_af44d4,
  moho::preregister_FastVectorCAniPoseBoneType
)
GPG_PREREGISTER_INIT(
  register_FastVectorCAniPoseBoneType_af44d4,
  moho::register_FastVectorCAniPoseBoneType
)
