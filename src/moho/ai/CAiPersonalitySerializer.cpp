// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/CAiPersonalitySerializer.h"

#include <cstdint>
#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/CAiPersonality.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  using SValuePair = moho::SAiPersonalityRange;

  class SValuePairTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Tears down one `SValuePair` reflection type-info object and releases
     * inherited `gpg::RType` field/base vector storage.
     */
    ~SValuePairTypeInfo() override;

    [[nodiscard]] const char* GetName() const override
    {
      return "SValuePair";
    }

    void Init() override
    {
      size_ = sizeof(SValuePair);
      gpg::RType::Init();
      Finish();
    }
  };
  SCFA_LAYOUT_ASSERT(sizeof(SValuePairTypeInfo) == 0x64, "SValuePairTypeInfo size must be 0x64");

  /**
   * Tears down one `SValuePair` reflection type-info object and releases
   * inherited `gpg::RType` field/base vector storage.
   */
  SValuePairTypeInfo::~SValuePairTypeInfo() = default;

  class SValuePairSerializer final : public gpg::SerHelperBase
  {
  public:
    /**
     * Default-constructs the `gpg::SerHelperBase` base (self-links `this` and splices it into the process-global
     * `sNewHelpers` pending list), then binds the load/save callback fields.
     */
    SValuePairSerializer();

    /**
     * -- unreferenced out-of-line copies of the same body. Unlinks this helper node from the serializer-helper list
     * (the `DListItem` base destructor).
     */
    ~SValuePairSerializer() = default;

    /**
     * Loads both `float` lanes of one `SValuePair`.
     */
    static void Deserialize(gpg::ReadArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);

    /**
     * Saves both `float` lanes of one `SValuePair`.
     */
    static void Serialize(gpg::WriteArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);

    /**
     * Binds `SValuePair` load/save callbacks into the reflected type descriptor. Dispatched by
     * `gpg::SerHelperBase::InitNewHelpers` when this helper is drained from the pending list (vtable slot 0).
     */
    void Init() override;

  public:
    gpg::RType::load_func_t mDeserialize;
    gpg::RType::save_func_t mSerialize;
  };
  SCFA_LAYOUT_ASSERT(
    offsetof(SValuePairSerializer, mDeserialize) == 0x0C,
    "SValuePairSerializer::mDeserialize offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SValuePairSerializer, mSerialize) == 0x10,
    "SValuePairSerializer::mSerialize offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SValuePairSerializer) == 0x14, "SValuePairSerializer size must be 0x14");

  [[nodiscard]] SValuePairTypeInfo* AcquireSValuePairTypeInfo()
  {
    static SValuePairTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Constructs and preregisters startup RTTI for `SValuePair`.
   */
  [[nodiscard]] gpg::RType* preregister_SValuePairTypeInfo()
  {
    SValuePairTypeInfo* const typeInfo = AcquireSValuePairTypeInfo();
    gpg::PreRegisterRType(typeid(SValuePair), typeInfo);
    return typeInfo;
  }

  // , which splices this helper into gpg::SerHelperBase::sNewHelpers;
  // gpg::SerHelperBase::InitNewHelpers() later dispatches Init() on it from
  // within the first ReadArchive/ WriteArchive construction. Its destructor
  // (~SValuePairSerializer) runs at normal static-duration teardown.
  SValuePairSerializer gSValuePairSerializer;

} // namespace

void SValuePairSerializer::Deserialize(
  gpg::ReadArchive* const archive,
  void* const objectPtr,
  const int,
  gpg::RRef* const
)
{
  if (!archive || objectPtr == 0) {
    return;
  }

  auto* const valuePair = static_cast<SValuePair*>(objectPtr);
  archive->ReadFloat(&valuePair->mMinValue);
  archive->ReadFloat(&valuePair->mMaxValue);
}

void SValuePairSerializer::Serialize(
  gpg::WriteArchive* const archive,
  void* const objectPtr,
  const int,
  gpg::RRef* const
)
{
  if (!archive || objectPtr == 0) {
    return;
  }

  const auto* const valuePair = static_cast<const SValuePair*>(objectPtr);
  archive->WriteFloat(valuePair->mMinValue);
  archive->WriteFloat(valuePair->mMaxValue);
}

/**
 * Default-constructs the `gpg::SerHelperBase` base (self-links and splices
 * into `sNewHelpers`) and binds the load/save callback fields.
 */
SValuePairSerializer::SValuePairSerializer()
  : mDeserialize(&SValuePairSerializer::Deserialize)
  , mSerialize(&SValuePairSerializer::Serialize)
{}

void SValuePairSerializer::Init()
{
  gpg::RType* const type = gpg::RTypeOf<SValuePair>();
  GPG_ASSERT(type != nullptr);
  GPG_ASSERT(type->serLoadFunc_ == nullptr || type->serLoadFunc_ == mDeserialize);
  GPG_ASSERT(type->serSaveFunc_ == nullptr || type->serSaveFunc_ == mSerialize);
  type->serLoadFunc_ = mDeserialize;
  type->serSaveFunc_ = mSerialize;
}

/**
 * Preregisters startup RTTI for the legacy AI `SValuePair` lane and installs
 * process-exit cleanup.
 */
void moho::register_SValuePairTypeInfo()
{
  (void)preregister_SValuePairTypeInfo();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SValuePairTypeInfo_95b24f,
  moho::register_SValuePairTypeInfo
)

GPG_PREREGISTER_INIT(
  preregister_SValuePairTypeInfo_95b24f,
  preregister_SValuePairTypeInfo
)
