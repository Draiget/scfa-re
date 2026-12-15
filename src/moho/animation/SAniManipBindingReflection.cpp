// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/animation/IAniManipulator.h"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/FastVector.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/reflection/Reflection.h"
#include "moho/animation/CAniPose.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace moho
{
  class SAniManipBindingTypeInfo final : public gpg::RType
  {
  public:
    ~SAniManipBindingTypeInfo() override;
    [[nodiscard]] const char* GetName() const override;
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SAniManipBindingTypeInfo) == 0x64, "SAniManipBindingTypeInfo size must be 0x64");
  /**
   * Constructs/preregisters startup RTTI metadata for `SAniManipBinding`.
   */
  gpg::RType* preregister_SAniManipBindingTypeInfo();

  /**
   * Preregisters `SAniManipBinding` RTTI.
   */
  void register_SAniManipBindingTypeInfo();

  /**
   * Constructs/preregisters startup RTTI metadata for `gpg::fastvector<SAniManipBinding>`.
   */
  gpg::RType* preregister_FastVectorSAniManipBindingType();

  /**
   * Preregisters `fastvector<SAniManipBinding>` RTTI.
   */
  void register_FastVectorSAniManipBindingType();
} // namespace moho

namespace gpg
{
  template <class T>
  class RFastVectorType;

  template <>
  class RFastVectorType<moho::SAniManipBinding> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~RFastVectorType() override;

    [[nodiscard]] const char* GetName() const override;
    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;
    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;
    void Init() override;
    /**
     * Returns a reflected reference to one animation binding.
     */
    gpg::RRef SubscriptIndex(void* obj, int ind) const override;
    /**
     * Returns the number of live animation bindings.
     */
    size_t GetCount(void* obj) const override;
    /**
     * Resizes animation bindings while preserving inline storage ownership.
     */
    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RFastVectorType<moho::SAniManipBinding>) == 0x68,
    "RFastVectorType<SAniManipBinding> size must be 0x68"
  );
} // namespace gpg

namespace
{
  using SAniManipBindingTypeInfo = moho::SAniManipBindingTypeInfo;
  using FastVectorSAniManipBindingType = gpg::RFastVectorType<moho::SAniManipBinding>;

  [[nodiscard]] SAniManipBindingTypeInfo* AcquireSAniManipBindingTypeInfo()
  {
    static SAniManipBindingTypeInfo sInstance;
    return &sInstance;
  }

  [[nodiscard]] FastVectorSAniManipBindingType* AcquireFastVectorSAniManipBindingType()
  {
    static FastVectorSAniManipBindingType sInstance;
    return &sInstance;
  }

  struct SAniManipBindingInline
  {
    moho::SAniManipBinding* begin = nullptr;
    moho::SAniManipBinding* end = nullptr;
    moho::SAniManipBinding* capacityEnd = nullptr;
    moho::SAniManipBinding* inlineStorage = nullptr;
  };
  SCFA_LAYOUT_ASSERT(sizeof(SAniManipBindingInline) == 0x10, "SAniManipBindingInline size must be 0x10");

  /**
   * Loads a `fastvector<SAniManipBinding>` runtime view and deserializes each element.
   */
  void LoadFastVectorSAniManipBinding(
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

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::SAniManipBinding>*>(objectPtr);
    moho::SAniManipBinding fill{};
    vec.resize(static_cast<std::size_t>(count), fill);

    gpg::RType* const elementType = gpg::RTypeOf<moho::SAniManipBinding>();
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      archive->Read(elementType, &vec[i], owner);
    }
  }

  /**
   * Saves a `fastvector<SAniManipBinding>` runtime view and serializes each element.
   */
  void SaveFastVectorSAniManipBinding(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const ownerRef
  )
  {
    if (!archive || objectPtr == 0) {
      return;
    }

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::SAniManipBinding>*>(objectPtr);
    const unsigned int count = static_cast<unsigned int>(vec.size());
    archive->WriteUInt(count);

    gpg::RType* const elementType = gpg::RTypeOf<moho::SAniManipBinding>();
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      archive->Write(elementType, &vec[i], owner);
    }
  }
} // namespace

namespace moho
{
  gpg::RType* SAniManipBinding::sType = nullptr;

  SAniManipBindingTypeInfo::~SAniManipBindingTypeInfo() = default;

  const char* SAniManipBindingTypeInfo::GetName() const
  {
    return "SAniManipBinding";
  }

  void SAniManipBindingTypeInfo::Init()
  {
    size_ = sizeof(SAniManipBinding);
    gpg::RType::Init();
    version_ = 2;
    Finish();
  }

  gpg::RType* preregister_SAniManipBindingTypeInfo()
  {
    SAniManipBindingTypeInfo* const typeInfo = AcquireSAniManipBindingTypeInfo();
    gpg::PreRegisterRType(typeid(SAniManipBinding), typeInfo);
    SAniManipBinding::sType = typeInfo;
    return typeInfo;
  }

  void register_SAniManipBindingTypeInfo()
  {
    (void)preregister_SAniManipBindingTypeInfo();
  }

} // namespace moho

namespace gpg
{
  RFastVectorType<moho::SAniManipBinding>::~RFastVectorType() = default;

  /**
   * Builds `fastvector<SAniManipBinding>` once and returns it.
   */
  const char* RFastVectorType<moho::SAniManipBinding>::GetName() const
  {
    static const fa::string sName =
      gpg::STR_Printf("fastvector<%s>", gpg::RTypeOf<moho::SAniManipBinding>()->GetName());
    return sName.c_str();
  }

  fa::string RFastVectorType<moho::SAniManipBinding>::GetLexical(
    const gpg::RRef& ref
  ) const
  {
    const fa::string base = gpg::RType::GetLexical(ref);
    return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
  }

  const gpg::RIndexed* RFastVectorType<moho::SAniManipBinding>::IsIndexed() const
  {
    return this;
  }

  void RFastVectorType<moho::SAniManipBinding>::Init()
  {
    SCFA_LAYOUT_ASSERT(
      sizeof(gpg::core::FastVectorInline<moho::SAniManipBinding>) == 0x10,
      "gpg::core::FastVectorInline<moho::SAniManipBinding> is 0x10 bytes on x86"
    );
    size_ = sizeof(gpg::core::FastVectorInline<moho::SAniManipBinding>);
    version_ = 1;
    serLoadFunc_ = &LoadFastVectorSAniManipBinding;
    serSaveFunc_ = &SaveFastVectorSAniManipBinding;
  }

  /**
   * Returns a reflected reference to one animation binding.
   */
  gpg::RRef RFastVectorType<moho::SAniManipBinding>::SubscriptIndex(
    void* obj,
    const int ind
  ) const
  {
    gpg::RRef out{};
    out.mType = gpg::RTypeOf<moho::SAniManipBinding>();
    out.mObj = nullptr;
    if (!obj || ind < 0) {
      return out;
    }

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::SAniManipBinding>*>(obj);
    if (vec.Data() == nullptr || static_cast<std::size_t>(ind) >= GetCount(obj)) {
      return out;
    }

    out.mObj = vec.Data() + ind;
    return out;
  }

  /**
   * Returns the number of live animation bindings.
   */
  size_t RFastVectorType<moho::SAniManipBinding>::GetCount(
    void* obj
  ) const
  {
    if (!obj) {
      return 0u;
    }

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::SAniManipBinding>*>(obj);
    if (vec.Data() == nullptr) {
      return 0u;
    }

    return vec.size();
  }

  /**
   * Resizes animation bindings while preserving inline storage ownership.
   */
  void RFastVectorType<moho::SAniManipBinding>::SetCount(
    void* obj,
    const int count
  ) const
  {
    if (!obj || count < 0) {
      return;
    }

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::SAniManipBinding>*>(obj);
    moho::SAniManipBinding fill{};
    vec.resize(static_cast<std::size_t>(count), fill);
  }
} // namespace gpg

namespace moho
{
  gpg::RType* preregister_FastVectorSAniManipBindingType()
  {
    FastVectorSAniManipBindingType* const typeInfo = AcquireFastVectorSAniManipBindingType();
    gpg::PreRegisterRType(typeid(gpg::fastvector<SAniManipBinding>), typeInfo);
    return typeInfo;
  }

  void register_FastVectorSAniManipBindingType()
  {
    (void)preregister_FastVectorSAniManipBindingType();
  }
} // namespace moho

namespace
{
  struct SAniManipBindingReflectionBootstrap
  {
    SAniManipBindingReflectionBootstrap()
    {
      moho::register_SAniManipBindingTypeInfo();
      moho::register_FastVectorSAniManipBindingType();
    }
  };

  [[maybe_unused]] SAniManipBindingReflectionBootstrap gSAniManipBindingReflectionBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_SAniManipBindingTypeInfo_c664d9,
  moho::preregister_SAniManipBindingTypeInfo
)
GPG_PREREGISTER_INIT(
  preregister_FastVectorSAniManipBindingType_c664d9,
  moho::preregister_FastVectorSAniManipBindingType
)
GPG_PREREGISTER_INIT(
  register_FastVectorSAniManipBindingType_c664d9,
  moho::register_FastVectorSAniManipBindingType
)

namespace moho
{
  /**
   * Deserializes one `SAniManipBinding` payload (one `int` bone index plus a pair of `ushort`/`short` halves combined
   * into the 32-bit flag word).
   */
  void SAniManipBinding::MemberDeserialize(
    gpg::ReadArchive* const archive,
    const int version,
    const gpg::RRef&
  )
  {
    if (version < 2) {
      moho::CAniPose* discardedAniPose = nullptr;
      const gpg::RRef nullOwner{};
      archive->ReadPointer(&discardedAniPose, &nullOwner);
    }

    archive->ReadInt(&mBoneIndex);
    unsigned short lowFlags = 0;
    short highFlags = 0;
    archive->ReadUShort(&lowFlags);
    archive->ReadShort(&highFlags);

    const std::uint32_t combined =
      static_cast<std::uint32_t>(lowFlags) | (static_cast<std::uint32_t>(static_cast<std::uint16_t>(highFlags)) << 16);
    mFlags = static_cast<std::int32_t>(combined);
  }

  /**
   * Serializes one `SAniManipBinding`, preserving the version-1 raw-pointer
   * compatibility lane when older archive versions are requested.
   */
  void SAniManipBinding::MemberSerialize(
    gpg::WriteArchive* const archive,
    const int version,
    const gpg::RRef&
  ) const
  {
    if (version < 2) {
      const gpg::RRef nullRef{};
      const gpg::RRef nullOwner{};
      gpg::WriteRawPointer(archive, nullRef, gpg::TrackedPointerState::Unowned, nullOwner);
    }

    archive->WriteInt(mBoneIndex);
    const std::uint32_t rawFlags = static_cast<std::uint32_t>(mFlags);
    archive->WriteUShort(static_cast<unsigned short>(rawFlags & 0xFFFFu));
    archive->WriteShort(static_cast<short>((rawFlags >> 16) & 0xFFFFu));
  }
} // namespace moho

namespace moho
{
  struct SAniManipBindingSerializer : gpg::SerSaveLoadHelper<SAniManipBinding>
  {};
} // namespace moho

namespace
{
  moho::SAniManipBindingSerializer gSAniManipBindingSerializer;
} // namespace
