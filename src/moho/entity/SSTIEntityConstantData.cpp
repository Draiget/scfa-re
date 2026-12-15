// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/entity/SSTIEntityConstantData.h"

#include <cstdint>
#include <cstdlib>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/utils/Global.h"
#include "moho/command/SSTITarget.h"
#include "moho/entity/REntityBlueprintTypeInfo.h"
#include "moho/entity/REntityBlueprint.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  class SSTIEntityConstantDataTypeInfo final : public gpg::RType
  {
  public:
    [[nodiscard]] const char* GetName() const override
    {
      return "SSTIEntityConstantData";
    }

    void Init() override
    {
      size_ = sizeof(moho::SSTIEntityConstantData);
      gpg::RType::Init();
      Finish();
    }
  };

  /**
   * codebase (vtable + `moho::TDatListItem` link pair + load/save callback
   * lanes = 0x14 bytes total).
   */
  struct SSTIEntityConstantDataSerializerHelperNode : public gpg::SerHelperBase
  {
    /**
     * Default-constructs the `gpg::SerHelperBase` base (self-links `this` and splices it into the pending `sNewHelpers`
     * list), binds the load/save callbacks and installs this helper's vtable.
     */
    SSTIEntityConstantDataSerializerHelperNode();

    /**
     * Unlinks this helper node from the serializer-helper list (the
     * `TDatListItem` base destructor).
     */
    ~SSTIEntityConstantDataSerializerHelperNode() = default;

    /**
     * Binds this helper's already-cited load/save callbacks (`DeserializeSSTIEntityConstantDataSerializerCallback` /
     * `SerializeSSTIEntityConstantDataSerializerCallback`) onto `SSTIEntityConstantData`'s reflected type descriptor.
     */
    void Init() override
    {
      gpg::RType* const type = gpg::RTypeOf<moho::SSTIEntityConstantData>();
      GPG_ASSERT(type != nullptr);
      GPG_ASSERT(type->serLoadFunc_ == nullptr);
      type->serLoadFunc_ = mSerLoadFunc;
      GPG_ASSERT(type->serSaveFunc_ == nullptr);
      type->serSaveFunc_ = mSerSaveFunc;
    }

    gpg::RType::load_func_t mSerLoadFunc = nullptr;
    gpg::RType::save_func_t mSerSaveFunc = nullptr;
  };
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityConstantDataSerializerHelperNode, mSerLoadFunc) == 0x0C,
    "SSTIEntityConstantDataSerializerHelperNode::mSerLoadFunc offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityConstantDataSerializerHelperNode, mSerSaveFunc) == 0x10,
    "SSTIEntityConstantDataSerializerHelperNode::mSerSaveFunc offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    sizeof(SSTIEntityConstantDataSerializerHelperNode) == 0x14,
    "SSTIEntityConstantDataSerializerHelperNode size must be 0x14"
  );

  SSTIEntityConstantDataSerializerHelperNode gSSTIEntityConstantDataSerializer;

  /**
   * Reflection load-callback facade for `SSTIEntityConstantData`. Forwards the reflected object pointer to
   * `SSTIEntityConstantData::MemberDeserialize`; `version` and the owner-ref lane are unused by the member.
   */
  void DeserializeSSTIEntityConstantDataSerializerCallback(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const
  )
  {
    auto* const data = static_cast<moho::SSTIEntityConstantData*>(objectPtr);
    if (data == nullptr) {
      return;
    }
    data->MemberDeserialize(archive);
  }

  /**
   * Reflection save-callback facade for `SSTIEntityConstantData`. Forwards the reflected object pointer to
   * `SSTIEntityConstantData::MemberSerialize`; `version` and the owner-ref lane are unused by the member.
   */
  void SerializeSSTIEntityConstantDataSerializerCallback(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const
  )
  {
    const auto* const data = static_cast<const moho::SSTIEntityConstantData*>(objectPtr);
    if (data == nullptr) {
      return;
    }
    data->MemberSerialize(archive);
  }

  /**
   * Binds this helper's load/save callbacks.
   */
  SSTIEntityConstantDataSerializerHelperNode::SSTIEntityConstantDataSerializerHelperNode()
    : mSerLoadFunc(&DeserializeSSTIEntityConstantDataSerializerCallback)
    , mSerSaveFunc(&SerializeSSTIEntityConstantDataSerializerCallback)
  {}

  [[nodiscard]] gpg::RType* ResolveEntIdType()
  {
    static gpg::RType* sType = nullptr;
    if (sType == nullptr) {
      sType = gpg::RTypeOf<moho::EntIdValue>();
    }
    return sType;
  }

  /**
   * Deserializes one reflected `EntId` value lane using lazy type lookup.
   */
  void DeserializeEntIdField(
    void* const valueStorage,
    gpg::ReadArchive* const archive
  )
  {
    if (archive == nullptr || valueStorage == nullptr) {
      return;
    }

    const gpg::RRef nullOwner{};
    gpg::RType* const entIdType = ResolveEntIdType();
    GPG_ASSERT(entIdType != nullptr);
    archive->Read(entIdType, valueStorage, nullOwner);
  }

  /**
   * Serializes one reflected `EntId` value lane using lazy type lookup.
   */
  void SerializeEntIdField(
    const void* const valueStorage,
    gpg::WriteArchive* const archive
  )
  {
    if (archive == nullptr || valueStorage == nullptr) {
      return;
    }

    const gpg::RRef nullOwner{};
    gpg::RType* const entIdType = ResolveEntIdType();
    GPG_ASSERT(entIdType != nullptr);
    archive->Write(entIdType, valueStorage, nullOwner);
  }
} // namespace

namespace moho
{
  /**
   * Constructs/preregisters RTTI metadata for `SSTIEntityConstantData`.
   */
  gpg::RType* preregister_SSTIEntityConstantDataTypeInfo()
  {
    static SSTIEntityConstantDataTypeInfo typeInfo;
    gpg::PreRegisterRType(typeid(SSTIEntityConstantData), &typeInfo);
    return &typeInfo;
  }

  /**
   * Deserializes entity id, unowned entity-blueprint pointer, and creation tick.
   */
  void SSTIEntityConstantData::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    if (archive == nullptr) {
      return;
    }

    const gpg::RRef nullOwner{};

    DeserializeEntIdField(&mEntityId, archive);
    archive->ReadPointer(&mBlueprint, &nullOwner);
    archive->ReadUInt(&mTickCreated);
  }

  /**
   * Serializes entity id, unowned entity-blueprint pointer, and creation tick.
   */
  void SSTIEntityConstantData::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    if (archive == nullptr) {
      return;
    }

    const gpg::RRef nullOwner{};

    SerializeEntIdField(&mEntityId, archive);

    archive->WritePointer<moho::REntityBlueprint>(mBlueprint, gpg::TrackedPointerState::Unowned, nullOwner);

    archive->WriteUInt(mTickCreated);
  }

  // `SSTIEntityConstantDataSerializer:: Serialize` above already calls
  // `SSTIEntityConstantData::MemberSerialize` directly.
} // namespace moho

namespace
{
  struct SSTIEntityConstantDataTypeInfoBootstrap
  {
    SSTIEntityConstantDataTypeInfoBootstrap()
    {
      (void)moho::preregister_SSTIEntityConstantDataTypeInfo();
    }
  };

  [[maybe_unused]] SSTIEntityConstantDataTypeInfoBootstrap gSSTIEntityConstantDataTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_SSTIEntityConstantDataTypeInfo_f23d45,
  moho::preregister_SSTIEntityConstantDataTypeInfo
)
