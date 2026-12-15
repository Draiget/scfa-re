// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "gpg/core/containers/FastVectorUIntReflection.h"

#include <cstddef>
#include <cstdint>
#include <typeinfo>

#include "gpg/core/containers/String.h"
#include "gpg/core/utils/Global.h"
#include "moho/ai/CAiFormationInstance.h"
#include "moho/entity/SSTIEntityVariableData.h"
#include "moho/sim/SOCellPos.h"
#include "moho/unit/core/Unit.h"
#include "moho/math/Vector3.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace gpg
{
  template <>
  class RFastVectorType<float> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~RFastVectorType() override;

    [[nodiscard]] const char* GetName() const override;
    /**
     * Returns base lexical text plus reflected vector size for one
     * `fastvector<float>` instance.
     */
    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;
    /**
     * Returns this indexed-interface lane for `fastvector<float>` reflection.
     */
    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;
    /**
     * Configures reflected element size/version and binds float fastvector
     * serializer callbacks.
     */
    void Init() override;
    /**
     * Builds one reflected element reference for `fastvector<float>[ind]`.
     */
    gpg::RRef SubscriptIndex(void* obj, int ind) const override;
    /**
     * Returns runtime element count for one reflected `fastvector<float>`.
     */
    size_t GetCount(void* obj) const override;
    /**
     * Resizes one reflected `fastvector<float>` and zero-fills new lanes.
     */
    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(RFastVectorType<float>) == 0x68, "RFastVectorType<float> size must be 0x68");

  /**
   * Reflection/indexing adapter for
   * `gpg::fastvector<moho::SSTIEntityAttachInfo>`. The element is a bare 4-byte
   * entity id, so `GetCount` divides the byte span by 4 with a shift rather
   * than a reciprocal multiply.
   */
  template <>
  class RFastVectorType<moho::SSTIEntityAttachInfo> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~RFastVectorType() override;

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;

    void Init() override;

    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RFastVectorType<moho::SSTIEntityAttachInfo>) == 0x68,
    "RFastVectorType<Moho::SSTIEntityAttachInfo> size must be 0x68"
  );

  /**
   * Reflection/indexing adapter for `gpg::fastvector<moho::UnitWeaponInfo>`.
   * `sizeof(UnitWeaponInfo)` is 0x98, so `GetCount` divides the byte span by
   * 152 through the compiler's reciprocal-multiply sequence.
   */
  template <>
  class RFastVectorType<moho::UnitWeaponInfo> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~RFastVectorType() override;

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;

    void Init() override;

    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RFastVectorType<moho::UnitWeaponInfo>) == 0x68,
    "RFastVectorType<Moho::UnitWeaponInfo> size must be 0x68"
  );

  /**
   * Reflection/indexing adapter for `gpg::fastvector<moho::SOffsetInfo>`.
   * `moho::SOffsetInfo` (CAiFormationInstance.h) is one formation group; it is
   * 0x4C bytes, so `GetCount` divides the byte span by 76.
   */
  template <>
  class RFastVectorType<moho::SOffsetInfo> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~RFastVectorType() override;

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;

    void Init() override;

    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RFastVectorType<moho::SOffsetInfo>) == 0x68,
    "RFastVectorType<Moho::SOffsetInfo> size must be 0x68"
  );

  /**
   * Reflection/indexing adapter for `gpg::fastvector<moho::SAssignedLocInfo>`.
   * The element (`SAssignedLocInfo`, CAiFormationInstance.h) is a
   * trivially-copyable 0x10-byte POD (2D position + footprint size + layer), so
   * `GetCount` divides the byte span by 16 with a shift.
   */
  template <>
  class RFastVectorType<moho::SAssignedLocInfo> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~RFastVectorType() override;

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;

    void Init() override;

    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RFastVectorType<moho::SAssignedLocInfo>) == 0x68,
    "RFastVectorType<Moho::SAssignedLocInfo> size must be 0x68"
  );

  template <>
  class RFastVectorType<fa::string> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~RFastVectorType() override;

    [[nodiscard]] const char* GetName() const override;
    /**
     * Returns base lexical text plus reflected vector size for one
     * `fastvector<fa::string>` instance.
     */
    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;
    /**
     * Returns this indexed-interface lane for `fastvector<fa::string>`
     * reflection.
     */
    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;
    /**
     * Configures reflected element size/version and binds string fastvector
     * serializer callbacks.
     */
    void Init() override;
    /**
     * Builds one reflected element reference for
     * `fastvector<fa::string>[ind]`.
     */
    gpg::RRef SubscriptIndex(void* obj, int ind) const override;
    /**
     * Returns runtime element count for one reflected
     * `fastvector<fa::string>`.
     */
    size_t GetCount(void* obj) const override;
    /**
     * Resizes one reflected `fastvector<fa::string>` and default-fills new
     * lanes with empty strings.
     */
    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(RFastVectorType<fa::string>) == 0x68, "RFastVectorType<fa::string> size must be 0x68");

  template <>
  class RFastVectorType<moho::math::Vector3f> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~RFastVectorType() override;

    [[nodiscard]] const char* GetName() const override;
    /**
     * Returns base lexical text plus reflected vector size for one
     * `fastvector<moho::math::Vector3f>` instance.
     */
    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;
    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;
    void Init() override;
    gpg::RRef SubscriptIndex(void* obj, int ind) const override;
    size_t GetCount(void* obj) const override;
    /**
     * Resizes one reflected `fastvector<moho::math::Vector3f>` lane and zero-fills
     * appended elements.
     */
    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RFastVectorType<moho::math::Vector3f>) == 0x68,
    "RFastVectorType<Vector3f> size must be 0x68"
  );
} // namespace gpg

namespace
{

  /**
   * Reads vector count and serialized uint lanes into reflected fastvector storage.
   */
  void LoadFastVectorUInt(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef*
  )
  {
    auto* const storage = objectPtr;
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    unsigned int count = 0;
    archive->ReadUInt(&count);

    const unsigned int fill = 0;
    gpg::FastVectorUIntResize(&fill, count, storage);

    auto& elements = *static_cast<gpg::core::FastVectorInline<unsigned int>*>(storage);
    for (unsigned int i = 0; i < count; ++i) {
      archive->ReadUInt(elements.Data() + (i));
    }
  }

  /**
   * Writes vector count and serialized uint lanes from reflected fastvector storage.
   */
  void SaveFastVectorUInt(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef*
  )
  {
    auto* const storage = objectPtr;
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    const auto& elements = *static_cast<const gpg::core::FastVectorInline<unsigned int>*>(storage);
    const unsigned int count = elements.Data() ? static_cast<unsigned int>(elements.Size()) : 0u;
    archive->WriteUInt(count);
    for (unsigned int i = 0; i < count; ++i) {
      archive->WriteUInt(elements.Data()[i]);
    }
  }

  [[nodiscard]] gpg::RFastVectorType<unsigned int>* AcquireFastVectorUIntType()
  {
    static gpg::RFastVectorType<unsigned int> sInstance;
    return &sInstance;
  }

  using FastVectorFloatType = gpg::RFastVectorType<float>;

  /**
   * Acquires startup-owned storage for `RFastVectorType<float>`.
   */
  [[nodiscard]] FastVectorFloatType* AcquireFastVectorFloatType()
  {
    static FastVectorFloatType sInstance;
    return &sInstance;
  }

  using FastVectorSSTIEntityAttachInfoType = gpg::RFastVectorType<moho::SSTIEntityAttachInfo>;
  using FastVectorUnitWeaponInfoType = gpg::RFastVectorType<moho::UnitWeaponInfo>;

  [[nodiscard]] FastVectorSSTIEntityAttachInfoType* AcquireFastVectorSSTIEntityAttachInfoType()
  {
    static FastVectorSSTIEntityAttachInfoType sInstance;
    return &sInstance;
  }

  [[nodiscard]] FastVectorUnitWeaponInfoType* AcquireFastVectorUnitWeaponInfoType()
  {
    static FastVectorUnitWeaponInfoType sInstance;
    return &sInstance;
  }

  using FastVectorSOffsetInfoType = gpg::RFastVectorType<moho::SOffsetInfo>;
  using FastVectorSAssignedLocInfoType = gpg::RFastVectorType<moho::SAssignedLocInfo>;

  [[nodiscard]] FastVectorSOffsetInfoType* AcquireFastVectorSOffsetInfoType()
  {
    static FastVectorSOffsetInfoType sInstance;
    return &sInstance;
  }

  [[nodiscard]] FastVectorSAssignedLocInfoType* AcquireFastVectorSAssignedLocInfoType()
  {
    static FastVectorSAssignedLocInfoType sInstance;
    return &sInstance;
  }

  /**
   * Resizes one runtime `fastvector<float>` lane to `newSize`, truncating or
   * appending `*fillValue` as needed.
   */
  [[nodiscard]] unsigned int FastVectorFloatResize(
    const float* fillValue,
    const unsigned int newSize,
    void* objectStorage
  )
  {
    auto& elements = *static_cast<gpg::core::FastVectorInline<float>*>(objectStorage);
    elements.resize(newSize, *fillValue);
    return static_cast<unsigned int>(elements.Size());
  }

  /**
   * Loads one reflected `fastvector<float>` payload from archive count + lanes.
   */
  void LoadFastVectorFloat(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef*
  )
  {
    auto* const storage = objectPtr;
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    unsigned int count = 0;
    archive->ReadUInt(&count);

    const float fill = 0.0f;
    (void)FastVectorFloatResize(&fill, count, storage);

    auto& elements = *static_cast<gpg::core::FastVectorInline<float>*>(storage);
    for (unsigned int i = 0; i < count; ++i) {
      archive->ReadFloat(elements.Data() + (i));
    }
  }

  /**
   * Saves one reflected `fastvector<float>` payload as archive count + lanes.
   */
  void SaveFastVectorFloat(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef*
  )
  {
    auto* const storage = objectPtr;
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    const auto& elements = *static_cast<const gpg::core::FastVectorInline<float>*>(storage);
    const unsigned int count = elements.Data() ? static_cast<unsigned int>(elements.Size()) : 0u;
    archive->WriteUInt(count);
    for (unsigned int i = 0; i < count; ++i) {
      archive->WriteFloat(elements.Data()[i]);
    }
  }

  using FastVectorStringType = gpg::RFastVectorType<fa::string>;

  [[nodiscard]] FastVectorStringType* AcquireFastVectorStringType()
  {
    static FastVectorStringType sInstance;
    return &sInstance;
  }

  void FastVectorStringResize(
    const fa::string* fillValue,
    const unsigned int newSize,
    void* objectStorage
  )
  {
    auto& elements = *static_cast<gpg::core::FastVectorInline<fa::string>*>(objectStorage);
    elements.resize(newSize, *fillValue);
  }

  /**
   * Loads one reflected `fastvector<fa::string>` payload from archive count
   * + lanes.
   */
  void LoadFastVectorString(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef*
  )
  {
    auto* const storage = objectPtr;
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    unsigned int count = 0;
    archive->ReadUInt(&count);

    const fa::string fill{};
    FastVectorStringResize(&fill, count, storage);

    auto& elements = *static_cast<gpg::core::FastVectorInline<fa::string>*>(storage);
    for (unsigned int i = 0; i < count; ++i) {
      archive->ReadString(elements.Data() + (i));
    }
  }

  /**
   * Saves one reflected `fastvector<fa::string>` payload as archive count +
   * lanes.
   */
  void SaveFastVectorString(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef*
  )
  {
    auto* const storage = objectPtr;
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    const auto& elements = *static_cast<const gpg::core::FastVectorInline<fa::string>*>(storage);
    const unsigned int count = elements.Data() ? static_cast<unsigned int>(elements.Size()) : 0u;
    archive->WriteUInt(count);
    for (unsigned int i = 0; i < count; ++i) {
      archive->WriteString(const_cast<fa::string*>(elements.Data() + (i)));
    }
  }

  using FastVectorVector3fType = gpg::RFastVectorType<moho::math::Vector3f>;

  [[nodiscard]] FastVectorVector3fType* AcquireFastVectorVector3fType()
  {
    static FastVectorVector3fType sInstance;
    return &sInstance;
  }

  // NOTE: CachedEntIdType() (the `moho::EntId::sType`-equivalent name-keyed
  // RType cache) and the `RFastVectorType<moho::EntId>` SerLoad/SerSave
  // callbacks that used it now live in FastVectorEntIdReflection.cpp, next to
  // the class they serve.

  // NOTE: CachedSOCellPosType() (the `moho::SOCellPos::sType` cache) and the
  // `RFastVectorType<moho::SOCellPos>` SerLoad/SerSave callbacks that used it
  // now live in FastVectorSOCellPosReflection.cpp, next to the class they
  // serve.

  /**
   * `SSTIEntityAttachInfo` is a bare 4-byte entity id, so a freshly grown lane
   * is stamped "no entity" rather than zeroed -- id 0 is a legal entity.
   */
  constexpr std::int32_t kInvalidAttachedEntityId = static_cast<std::int32_t>(0xF0000000u);

  [[nodiscard]] gpg::RType* CachedUnitWeaponInfoType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::RTypeOf<moho::UnitWeaponInfo>();
    }
    return cached;
  }

  /**
   * `RIndexed::SetCount` slot of the `fastvector<UnitWeaponInfo>` reflection descriptor. Default-constructs one
   * prototype, resizes the reflected vector to `count`.
   */
  void SetFastVectorUnitWeaponInfoCount(
    void* const vector,
    const int count
  )
  {
    moho::UnitWeaponInfo fill;
    static_cast<gpg::core::FastVectorInline<moho::UnitWeaponInfo>*>(vector)->resize(
      static_cast<unsigned int>(count), fill
    );
  }

  void FastVectorVector3fResize(
    const moho::math::Vector3f* fillValue,
    const unsigned int newSize,
    void* objectStorage
  )
  {
    auto& elements = *static_cast<gpg::core::FastVectorInline<moho::math::Vector3f>*>(objectStorage);
    elements.resize(newSize, *fillValue);
  }

  /**
   * Reads serialized count for one reflected `fastvector<moho::math::Vector3f>`, resizes backing storage with zeroed
   * fill lanes, then deserializes each element through `ReadArchive::Read`.
   */
  void LoadFastVectorVector3f(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const storage = objectPtr;
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    unsigned int count = 0;
    archive->ReadUInt(&count);

    const moho::math::Vector3f fill{};
    FastVectorVector3fResize(&fill, count, storage);

    auto& elements = *static_cast<gpg::core::FastVectorInline<moho::math::Vector3f>*>(storage);
    gpg::RType* const vector3Type = gpg::RTypeOf<moho::math::Vector3f>();
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      archive->Read(vector3Type, elements.Data() + (i), owner);
    }
  }

  /**
   * Reads count for one reflected `fastvector<moho::SSTIEntityAttachInfo>`, resizes with invalid-id sentinel fill
   * (`0xF0000000`), then deserializes each lane through `ReadArchive::Read`.
   */
  void LoadFastVectorSSTIEntityAttachInfo(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const storage = objectPtr;
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    unsigned int count = 0;
    archive->ReadUInt(&count);

    moho::SSTIEntityAttachInfo fill{};
    fill.mAttachedEntityId = kInvalidAttachedEntityId;
    auto& elements = *static_cast<gpg::core::FastVectorInline<moho::SSTIEntityAttachInfo>*>(storage);
    elements.resize(count, fill);

    gpg::RType* const attachInfoType = gpg::RTypeOf<moho::SSTIEntityAttachInfo>();
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      archive->Read(attachInfoType, elements.Data() + (i), owner);
    }
  }

  /**
   * Writes one reflected `fastvector<moho::math::Vector3f>` payload as archive count
   * plus per-lane `WriteArchive::Write` serialization.
   */
  void SaveFastVectorVector3f(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const storage = objectPtr;
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    const auto& elements = *static_cast<const gpg::core::FastVectorInline<moho::math::Vector3f>*>(storage);
    const unsigned int count = elements.Data() ? static_cast<unsigned int>(elements.Size()) : 0u;
    archive->WriteUInt(count);

    gpg::RType* const vector3Type = gpg::RTypeOf<moho::math::Vector3f>();
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      archive->Write(vector3Type, elements.Data() + (i), owner);
    }
  }

  /**
   * Writes one reflected `fastvector<moho::SSTIEntityAttachInfo>` payload as
   * archive count plus per-lane reflected attach-info serialization.
   */
  void SaveFastVectorSSTIEntityAttachInfo(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const storage = objectPtr;
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    const auto& elements = *static_cast<const gpg::core::FastVectorInline<moho::SSTIEntityAttachInfo>*>(storage);
    const unsigned int count = elements.Data() ? static_cast<unsigned int>(elements.Size()) : 0u;
    archive->WriteUInt(count);

    gpg::RType* const attachInfoType = gpg::RTypeOf<moho::SSTIEntityAttachInfo>();
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      archive->Write(attachInfoType, elements.Data() + (i), owner);
    }
  }

  /**
   * Reads the serialized lane count, grows the reflected `fastvector<UnitWeaponInfo>` to that count -- copy-filling
   * appended lanes from a freshly default-constructed prototype.
   */
  void LoadFastVectorUnitWeaponInfo(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const storage = objectPtr;
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    unsigned int count = 0;
    archive->ReadUInt(&count);

    {
      moho::UnitWeaponInfo fill;
      static_cast<gpg::core::FastVectorInline<moho::UnitWeaponInfo>*>(storage)->resize(count, fill);
    }

    gpg::RType* const weaponInfoType = CachedUnitWeaponInfoType();
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    auto& elements = *static_cast<gpg::core::FastVectorInline<moho::UnitWeaponInfo>*>(storage);
    for (unsigned int i = 0; i < count; ++i) {
      archive->Read(weaponInfoType, elements.Data() + (i), owner);
    }
  }
} // namespace

gpg::RType* gpg::ResolveFastVectorUIntType()
{
  return gpg::LookupRType(typeid(gpg::fastvector<unsigned int>));
}

/**
 * Constructs the `fastvector<unsigned int>` reflection descriptor.
 */
void gpg::register_RFastVectorType_uint()
{
  (void)AcquireFastVectorUIntType();
}

/**
 * Resizes reflected dword-array fastvector storage and fills newly appended
 * lanes with `*fillValue`.
 */
void gpg::FastVectorUIntResize(
  const unsigned int* fillValue,
  const unsigned int newSize,
  void* objectStorage
)
{
  auto& elements = *static_cast<gpg::core::FastVectorInline<unsigned int>*>(objectStorage);
  elements.resize(newSize, *fillValue);
}

/**
 * Resizes reflected `moho::SOCellPos` fastvector storage and fills newly
 * appended lanes with `*fillValue`.
 */
void gpg::FastVectorSOCellPosResize(
  const moho::SOCellPos* fillValue,
  const unsigned int newSize,
  void* objectStorage
)
{
  auto& elements = *static_cast<gpg::core::FastVectorInline<moho::SOCellPos>*>(objectStorage);
  elements.resize(newSize, *fillValue);
}

gpg::RFastVectorType<unsigned int>::RFastVectorType()
  : gpg::RType()
  , gpg::RIndexed()
{
  gpg::PreRegisterRType(typeid(gpg::fastvector<unsigned int>), this);
}

gpg::RFastVectorType<unsigned int>::~RFastVectorType() = default;

/**
 * Builds `fastvector<unsigned int>` once and returns it.
 */
const char* gpg::RFastVectorType<unsigned int>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("fastvector<%s>", gpg::RTypeOf<unsigned int>()->GetName());
  return sName.c_str();
}

fa::string gpg::RFastVectorType<unsigned int>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

const gpg::RIndexed* gpg::RFastVectorType<unsigned int>::IsIndexed() const
{
  return this;
}

void gpg::RFastVectorType<unsigned int>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(gpg::core::FastVectorInline<unsigned int>) == 0x10,
    "gpg::core::FastVectorInline<unsigned int> is 0x10 bytes on x86"
  );
  size_ = sizeof(gpg::core::FastVectorInline<unsigned int>);
  version_ = 1;
  serLoadFunc_ = &LoadFastVectorUInt;
  serSaveFunc_ = &SaveFastVectorUInt;
}

gpg::RRef gpg::RFastVectorType<unsigned int>::SubscriptIndex(
  void* obj,
  const int ind
) const
{
  GPG_ASSERT(ind >= 0);
  GPG_ASSERT(obj != nullptr);
  if (!obj) {
    gpg::RRef out{};
    out.mType = gpg::RTypeOf<unsigned int>();
    out.mObj = nullptr;
    return out;
  }

  auto& elements = *static_cast<gpg::core::FastVectorInline<unsigned int>*>(obj);
  GPG_ASSERT(elements.Data() != nullptr);
  GPG_ASSERT(static_cast<std::size_t>(ind) < GetCount(obj));

  gpg::RRef out{};
  out.mType = gpg::RTypeOf<unsigned int>();
  if (ind < 0 || !elements.Data() || static_cast<std::size_t>(ind) >= GetCount(obj)) {
    out.mObj = nullptr;
    return out;
  }

  out.mObj = elements.Data() + (static_cast<std::size_t>(ind));
  return out;
}

size_t gpg::RFastVectorType<unsigned int>::GetCount(
  void* obj
) const
{
  if (!obj) {
    return 0u;
  }

  const auto& elements = *static_cast<const gpg::core::FastVectorInline<unsigned int>*>(obj);
  if (!elements.Data()) {
    return 0u;
  }
  return elements.Size();
}

void gpg::RFastVectorType<unsigned int>::SetCount(
  void* obj,
  const int count
) const
{
  GPG_ASSERT(obj != nullptr);
  GPG_ASSERT(count >= 0);
  if (!obj || count < 0) {
    return;
  }

  const unsigned int fill = 0;
  gpg::FastVectorUIntResize(&fill, static_cast<unsigned int>(count), obj);
}

/**
 * Constructs and preregisters startup RTTI descriptor for `gpg::fastvector<float>`.
 */
namespace gpg
{
  gpg::RType* preregister_FastVectorFloatType()
  {
    FastVectorFloatType* const type = AcquireFastVectorFloatType();
    gpg::PreRegisterRType(typeid(gpg::fastvector<float>), type);
    return type;
  }

  /**
   * Startup wrapper that preregisters `gpg::fastvector<float>` and installs
   * process-exit teardown through `atexit`.
   */
  void register_FastVectorFloatType()
  {
    (void)preregister_FastVectorFloatType();
  }
} // namespace gpg

gpg::RFastVectorType<float>::~RFastVectorType() = default;

/**
 * Builds `fastvector<float>` once and returns it.
 */
const char* gpg::RFastVectorType<float>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("fastvector<%s>", gpg::RTypeOf<float>()->GetName());
  return sName.c_str();
}

/**
 * Returns base lexical text plus reflected vector size for one
 * `fastvector<float>` instance.
 */
fa::string gpg::RFastVectorType<float>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

/**
 * Returns this indexed-interface lane for `fastvector<float>` reflection.
 */
const gpg::RIndexed* gpg::RFastVectorType<float>::IsIndexed() const
{
  return this;
}

/**
 * Configures reflected element size/version and binds float fastvector
 * serializer callbacks.
 */
void gpg::RFastVectorType<float>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(gpg::core::FastVectorInline<float>) == 0x10, "gpg::core::FastVectorInline<float> is 0x10 bytes on x86"
  );
  size_ = sizeof(gpg::core::FastVectorInline<float>);
  version_ = 1;
  serLoadFunc_ = &LoadFastVectorFloat;
  serSaveFunc_ = &SaveFastVectorFloat;
}

/**
 * Builds one reflected element reference for `fastvector<float>[ind]`.
 */
gpg::RRef gpg::RFastVectorType<float>::SubscriptIndex(
  void* obj,
  const int ind
) const
{
  GPG_ASSERT(ind >= 0);
  GPG_ASSERT(obj != nullptr);
  if (!obj) {
    gpg::RRef out{};
    out.mType = gpg::RTypeOf<float>();
    out.mObj = nullptr;
    return out;
  }

  auto& elements = *static_cast<gpg::core::FastVectorInline<float>*>(obj);
  GPG_ASSERT(elements.Data() != nullptr);
  GPG_ASSERT(static_cast<std::size_t>(ind) < GetCount(obj));

  gpg::RRef out{};
  out.mType = gpg::RTypeOf<float>();
  if (ind < 0 || !elements.Data() || static_cast<std::size_t>(ind) >= GetCount(obj)) {
    out.mObj = nullptr;
    return out;
  }

  out.mObj = elements.Data() + (static_cast<std::size_t>(ind));
  return out;
}

/**
 * Returns runtime element count for one reflected `fastvector<float>`.
 */
size_t gpg::RFastVectorType<float>::GetCount(
  void* obj
) const
{
  if (!obj) {
    return 0u;
  }

  const auto& elements = *static_cast<const gpg::core::FastVectorInline<float>*>(obj);
  if (!elements.Data()) {
    return 0u;
  }
  return elements.Size();
}

/**
 * Resizes one reflected `fastvector<float>` and zero-fills new lanes.
 */
void gpg::RFastVectorType<float>::SetCount(
  void* obj,
  const int count
) const
{
  GPG_ASSERT(obj != nullptr);
  GPG_ASSERT(count >= 0);
  if (!obj || count < 0) {
    return;
  }

  const float fill = 0.0f;
  (void)FastVectorFloatResize(&fill, static_cast<unsigned int>(count), obj);
}

// ---------------------------------------------------------------------------
// gpg::RFastVectorType<moho::SSTIEntityAttachInfo>

namespace gpg
{
  /**
   * Constructs the static `RFastVectorType<moho::SSTIEntityAttachInfo>` descriptor in place -- and preregisters it
   * under `typeid(gpg::fastvector<moho::SSTIEntityAttachInfo>)`.
   */
  gpg::RType* preregister_FastVectorSSTIEntityAttachInfoType()
  {
    FastVectorSSTIEntityAttachInfoType* const type = AcquireFastVectorSSTIEntityAttachInfoType();
    gpg::PreRegisterRType(typeid(gpg::fastvector<moho::SSTIEntityAttachInfo>), type);
    return type;
  }

  /**
   * Startup wrapper that preregisters
   * `gpg::fastvector<moho::SSTIEntityAttachInfo>`.
   */
  void register_FastVectorSSTIEntityAttachInfoType()
  {
    (void)preregister_FastVectorSSTIEntityAttachInfoType();
  }
} // namespace gpg

gpg::RFastVectorType<moho::SSTIEntityAttachInfo>::~RFastVectorType() = default;

/**
 * Builds `fastvector<SSTIEntityAttachInfo>` once and returns it.
 */
const char* gpg::RFastVectorType<moho::SSTIEntityAttachInfo>::GetName() const
{
  static const fa::string sName =
    gpg::STR_Printf("fastvector<%s>", gpg::RTypeOf<moho::SSTIEntityAttachInfo>()->GetName());
  return sName.c_str();
}

/**
 * Renders `"<base RType lexical>, size=<count>"`.
 */
fa::string gpg::RFastVectorType<moho::SSTIEntityAttachInfo>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

const gpg::RIndexed* gpg::RFastVectorType<moho::SSTIEntityAttachInfo>::IsIndexed() const
{
  return this;
}

void gpg::RFastVectorType<moho::SSTIEntityAttachInfo>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(gpg::core::FastVectorInline<moho::SSTIEntityAttachInfo>) == 0x10,
    "gpg::core::FastVectorInline<moho::SSTIEntityAttachInfo> is 0x10 bytes on x86"
  );
  size_ = sizeof(gpg::core::FastVectorInline<moho::SSTIEntityAttachInfo>);
  version_ = 1;
  serLoadFunc_ = &LoadFastVectorSSTIEntityAttachInfo;
  serSaveFunc_ = &SaveFastVectorSSTIEntityAttachInfo;
}

/**
 * Builds one reflected element reference for `fastvector<SSTIEntityAttachInfo>[ind]`. Element stride is 4 bytes, so
 * none is added here.
 */
gpg::RRef gpg::RFastVectorType<moho::SSTIEntityAttachInfo>::SubscriptIndex(
  void* obj,
  const int ind
) const
{
  auto& elements = *static_cast<gpg::core::FastVectorInline<moho::SSTIEntityAttachInfo>*>(obj);
  gpg::RRef out{};
  out = gpg::MakeRRef<moho::SSTIEntityAttachInfo>(elements.Data() + (static_cast<std::size_t>(ind)));
  return out;
}

/**
 * Returns the lane count as `(end - begin) >> 2` -- a shift rather than a
 * reciprocal multiply, because `sizeof(SSTIEntityAttachInfo)` is 4.
 */
size_t gpg::RFastVectorType<moho::SSTIEntityAttachInfo>::GetCount(
  void* obj
) const
{
  const auto& elements = *static_cast<const gpg::core::FastVectorInline<moho::SSTIEntityAttachInfo>*>(obj);
  return elements.Size();
}

/**
 * Resizes the reflected lane, stamping appended entries with the invalid-EntId
 * sentinel rather than zero -- entity id 0 is a legal id.
 */
void gpg::RFastVectorType<moho::SSTIEntityAttachInfo>::SetCount(
  void* obj,
  const int count
) const
{
  moho::SSTIEntityAttachInfo fill{};
  fill.mAttachedEntityId = kInvalidAttachedEntityId;
  auto& elements = *static_cast<gpg::core::FastVectorInline<moho::SSTIEntityAttachInfo>*>(obj);
  elements.resize(static_cast<unsigned int>(count), fill);
}

// ---------------------------------------------------------------------------
// gpg::RFastVectorType<moho::UnitWeaponInfo>

namespace gpg
{
  /**
   * Constructs the static `RFastVectorType<moho::UnitWeaponInfo>` descriptor in place -- and preregisters it under
   * `typeid(gpg::fastvector<moho::UnitWeaponInfo>)` before returning it.
   */
  gpg::RType* preregister_FastVectorUnitWeaponInfoType()
  {
    FastVectorUnitWeaponInfoType* const type = AcquireFastVectorUnitWeaponInfoType();
    gpg::PreRegisterRType(typeid(gpg::fastvector<moho::UnitWeaponInfo>), type);
    return type;
  }

  /**
   * Startup wrapper that preregisters `gpg::fastvector<moho::UnitWeaponInfo>`.
   */
  void register_FastVectorUnitWeaponInfoType()
  {
    (void)preregister_FastVectorUnitWeaponInfoType();
  }
} // namespace gpg

gpg::RFastVectorType<moho::UnitWeaponInfo>::~RFastVectorType() = default;

/**
 * Builds `fastvector<UnitWeaponInfo>` once and returns it.
 */
const char* gpg::RFastVectorType<moho::UnitWeaponInfo>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("fastvector<%s>", CachedUnitWeaponInfoType()->GetName());
  return sName.c_str();
}

/**
 * Renders `"<base RType lexical>, size=<count>"`.
 */
fa::string gpg::RFastVectorType<moho::UnitWeaponInfo>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

const gpg::RIndexed* gpg::RFastVectorType<moho::UnitWeaponInfo>::IsIndexed() const
{
  return this;
}

void gpg::RFastVectorType<moho::UnitWeaponInfo>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(gpg::core::FastVectorInline<moho::UnitWeaponInfo>) == 0x10,
    "gpg::core::FastVectorInline<moho::UnitWeaponInfo> is 0x10 bytes on x86"
  );
  size_ = sizeof(gpg::core::FastVectorInline<moho::UnitWeaponInfo>);
  version_ = 1;
  serLoadFunc_ = &LoadFastVectorUnitWeaponInfo;
  serSaveFunc_ = &gpg::SaveFastVectorUnitWeaponInfo;
}

/**
 * Builds one reflected element reference for `fastvector<UnitWeaponInfo>[ind]`.
 * Element stride is 0x98, matching `sizeof(UnitWeaponInfo)`.
 */
gpg::RRef gpg::RFastVectorType<moho::UnitWeaponInfo>::SubscriptIndex(
  void* obj,
  const int ind
) const
{
  auto& elements = *static_cast<gpg::core::FastVectorInline<moho::UnitWeaponInfo>*>(obj);
  gpg::RRef out{};
  gpg::RRef_UnitWeaponInfo(&out, elements.Data() + (static_cast<std::size_t>(ind)));
  return out;
}

/**
 * Returns the lane count as `(end - begin) / 0x98`.
 */
size_t gpg::RFastVectorType<moho::UnitWeaponInfo>::GetCount(
  void* obj
) const
{
  const auto& elements = *static_cast<const gpg::core::FastVectorInline<moho::UnitWeaponInfo>*>(obj);
  return elements.Size();
}

void gpg::RFastVectorType<moho::UnitWeaponInfo>::SetCount(
  void* obj,
  const int count
) const
{
  SetFastVectorUnitWeaponInfoCount(obj, count);
}

// ---------------------------------------------------------------------------
// gpg::RFastVectorType<moho::SOffsetInfo>
//
// The SetCount/SerLoad/SerSave bodies live in CAiFormationInstance.cpp
// (as `moho::SetFastVectorSOffsetInfoCount`/`moho::LoadFastVectorSOffsetInfo`/
// `moho::SaveFastVectorSOffsetInfo`) beside the `SOffsetInfo` element type
// they resize and serialize.
// ---------------------------------------------------------------------------

namespace gpg
{
  /**
   * Constructs the static `RFastVectorType<moho::SOffsetInfo>` descriptor in place -- and preregisters it under
   * `typeid(gpg::fastvector<moho::SOffsetInfo>)`.
   */
  gpg::RType* preregister_FastVectorSOffsetInfoType()
  {
    FastVectorSOffsetInfoType* const type = AcquireFastVectorSOffsetInfoType();
    gpg::PreRegisterRType(typeid(gpg::fastvector<moho::SOffsetInfo>), type);
    return type;
  }

  /**
   * Startup wrapper that preregisters `gpg::fastvector<moho::SOffsetInfo>`.
   */
  void register_FastVectorSOffsetInfoType()
  {
    (void)preregister_FastVectorSOffsetInfoType();
  }
} // namespace gpg

gpg::RFastVectorType<moho::SOffsetInfo>::~RFastVectorType() = default;

/**
 * Builds `fastvector<SOffsetInfo>` once and returns it.
 */
const char* gpg::RFastVectorType<moho::SOffsetInfo>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("fastvector<%s>", gpg::RTypeOf<moho::SOffsetInfo>()->GetName());
  return sName.c_str();
}

/**
 * Renders `"<base RType lexical>, size=<count>"`.
 */
fa::string gpg::RFastVectorType<moho::SOffsetInfo>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

const gpg::RIndexed* gpg::RFastVectorType<moho::SOffsetInfo>::IsIndexed() const
{
  return this;
}

void gpg::RFastVectorType<moho::SOffsetInfo>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(gpg::core::FastVectorInline<moho::SOffsetInfo>) == 0x10,
    "gpg::core::FastVectorInline<moho::SOffsetInfo> is 0x10 bytes on x86"
  );
  size_ = sizeof(gpg::core::FastVectorInline<moho::SOffsetInfo>);
  version_ = 1;
  serLoadFunc_ = &moho::LoadFastVectorSOffsetInfo;
  serSaveFunc_ = &moho::SaveFastVectorSOffsetInfo;
}

/**
 * Builds one reflected element reference for `fastvector<SOffsetInfo>[ind]`.
 * Element stride is 0x4C, matching `sizeof(SOffsetInfo)`.
 */
gpg::RRef gpg::RFastVectorType<moho::SOffsetInfo>::SubscriptIndex(
  void* obj,
  const int ind
) const
{
  auto& elements = *static_cast<gpg::core::FastVectorInline<moho::SOffsetInfo>*>(obj);
  gpg::RRef out{};
  gpg::RRef_SOffsetInfo(&out, elements.Data() + (static_cast<std::size_t>(ind)));
  return out;
}

/**
 * Returns the lane count as `(end - begin) / 76`, matching `sizeof(SOffsetInfo)`.
 */
size_t gpg::RFastVectorType<moho::SOffsetInfo>::GetCount(
  void* obj
) const
{
  const auto& elements = *static_cast<const gpg::core::FastVectorInline<moho::SOffsetInfo>*>(obj);
  return elements.Size();
}

void gpg::RFastVectorType<moho::SOffsetInfo>::SetCount(
  void* obj,
  const int count
) const
{
  moho::SetFastVectorSOffsetInfoCount(obj, count);
}

// ---------------------------------------------------------------------------
// gpg::RFastVectorType<moho::SAssignedLocInfo>
//
// The SetCount/SerLoad/SerSave bodies live in CAiFormationInstance.cpp for
// symmetry with `SOffsetInfo`'s, even though `SAssignedLocInfo` is a plain
// POD (no lane-entry-specific dependency); this keeps every fastvector
// callback for the formation-lane subsystem's element types in one place.
// ---------------------------------------------------------------------------

namespace gpg
{
  /**
   * Constructs the static `RFastVectorType<moho::SAssignedLocInfo>` descriptor in place -- and preregisters it under
   * `typeid(gpg::fastvector<moho::SAssignedLocInfo>)`.
   */
  gpg::RType* preregister_FastVectorSAssignedLocInfoType()
  {
    FastVectorSAssignedLocInfoType* const type = AcquireFastVectorSAssignedLocInfoType();
    gpg::PreRegisterRType(typeid(gpg::fastvector<moho::SAssignedLocInfo>), type);
    return type;
  }

  /**
   * Startup wrapper that preregisters
   * `gpg::fastvector<moho::SAssignedLocInfo>`.
   */
  void register_FastVectorSAssignedLocInfoType()
  {
    (void)preregister_FastVectorSAssignedLocInfoType();
  }
} // namespace gpg

gpg::RFastVectorType<moho::SAssignedLocInfo>::~RFastVectorType() = default;

/**
 * Builds `fastvector<SAssignedLocInfo>` once and returns it.
 */
const char* gpg::RFastVectorType<moho::SAssignedLocInfo>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("fastvector<%s>", gpg::RTypeOf<moho::SAssignedLocInfo>()->GetName());
  return sName.c_str();
}

fa::string gpg::RFastVectorType<moho::SAssignedLocInfo>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

const gpg::RIndexed* gpg::RFastVectorType<moho::SAssignedLocInfo>::IsIndexed() const
{
  return this;
}

void gpg::RFastVectorType<moho::SAssignedLocInfo>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(gpg::core::FastVectorInline<moho::SAssignedLocInfo>) == 0x10,
    "gpg::core::FastVectorInline<moho::SAssignedLocInfo> is 0x10 bytes on x86"
  );
  size_ = sizeof(gpg::core::FastVectorInline<moho::SAssignedLocInfo>);
  version_ = 1;
  serLoadFunc_ = &moho::LoadFastVectorSAssignedLocInfo;
  serSaveFunc_ = &moho::SaveFastVectorSAssignedLocInfo;
}

/**
 * Builds one reflected element reference for `fastvector<SAssignedLocInfo>[ind]`.
 * Element stride is 0x10, matching `sizeof(SAssignedLocInfo)`.
 */
gpg::RRef gpg::RFastVectorType<moho::SAssignedLocInfo>::SubscriptIndex(
  void* obj,
  const int ind
) const
{
  auto& elements = *static_cast<gpg::core::FastVectorInline<moho::SAssignedLocInfo>*>(obj);
  gpg::RRef out{};
  gpg::RRef_SAssignedLocInfo(&out, elements.Data() + (static_cast<std::size_t>(ind)));
  return out;
}

/**
 * Returns the lane count as `(end - begin) >> 4` -- a shift rather than a
 * reciprocal multiply, because `sizeof(SAssignedLocInfo)` is 16.
 */
size_t gpg::RFastVectorType<moho::SAssignedLocInfo>::GetCount(
  void* obj
) const
{
  const auto& elements = *static_cast<const gpg::core::FastVectorInline<moho::SAssignedLocInfo>*>(obj);
  return elements.Size();
}

void gpg::RFastVectorType<moho::SAssignedLocInfo>::SetCount(
  void* obj,
  const int count
) const
{
  moho::SetFastVectorSAssignedLocInfoCount(obj, count);
}

/**
 * Constructs and preregisters startup RTTI descriptor for `gpg::fastvector<fa::string>`.
 */
namespace gpg
{
  gpg::RType* preregister_FastVectorStringType()
  {
    FastVectorStringType* const type = AcquireFastVectorStringType();
    gpg::PreRegisterRType(typeid(gpg::fastvector<fa::string>), type);
    return type;
  }

  /**
   * Startup wrapper that preregisters `gpg::fastvector<fa::string>` and installs
   * process-exit teardown through `atexit`.
   */
  void register_FastVectorStringType()
  {
    (void)preregister_FastVectorStringType();
  }
} // namespace gpg

gpg::RFastVectorType<fa::string>::~RFastVectorType() = default;

/**
 * Builds `fastvector<std::string>` once and returns it.
 */
const char* gpg::RFastVectorType<fa::string>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("fastvector<%s>", gpg::RTypeOf<fa::string>()->GetName());
  return sName.c_str();
}

/**
 * Returns base lexical text plus reflected vector size for one
 * `fastvector<fa::string>` instance.
 */
fa::string gpg::RFastVectorType<fa::string>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

/**
 * Returns this indexed-interface lane for `fastvector<fa::string>`
 * reflection.
 */
const gpg::RIndexed* gpg::RFastVectorType<fa::string>::IsIndexed() const
{
  return this;
}

/**
 * Configures reflected element size/version and binds string fastvector
 * serializer callbacks.
 */
void gpg::RFastVectorType<fa::string>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(gpg::core::FastVectorInline<fa::string>) == 0x10,
    "gpg::core::FastVectorInline<fa::string> is 0x10 bytes on x86"
  );
  size_ = sizeof(gpg::core::FastVectorInline<fa::string>);
  version_ = 1;
  serLoadFunc_ = &LoadFastVectorString;
  serSaveFunc_ = &SaveFastVectorString;
}

/**
 * Builds one reflected element reference for `fastvector<fa::string>[ind]`.
 */
gpg::RRef gpg::RFastVectorType<fa::string>::SubscriptIndex(
  void* obj,
  const int ind
) const
{
  GPG_ASSERT(ind >= 0);
  GPG_ASSERT(obj != nullptr);
  if (!obj) {
    gpg::RRef out{};
    out.mType = gpg::RTypeOf<fa::string>();
    out.mObj = nullptr;
    return out;
  }

  auto& elements = *static_cast<gpg::core::FastVectorInline<fa::string>*>(obj);
  GPG_ASSERT(elements.Data() != nullptr);
  GPG_ASSERT(static_cast<std::size_t>(ind) < GetCount(obj));

  gpg::RRef out{};
  out.mType = gpg::RTypeOf<fa::string>();
  if (ind < 0 || !elements.Data() || static_cast<std::size_t>(ind) >= GetCount(obj)) {
    out.mObj = nullptr;
    return out;
  }

  out.mObj = elements.Data() + (static_cast<std::size_t>(ind));
  return out;
}

/**
 * Returns runtime element count for one reflected
 * `fastvector<fa::string>`.
 */
size_t gpg::RFastVectorType<fa::string>::GetCount(
  void* obj
) const
{
  if (!obj) {
    return 0u;
  }

  const auto& elements = *static_cast<const gpg::core::FastVectorInline<fa::string>*>(obj);
  if (!elements.Data()) {
    return 0u;
  }
  return elements.Size();
}

/**
 * Resizes one reflected `fastvector<fa::string>` and default-fills new
 * lanes with empty strings.
 */
void gpg::RFastVectorType<fa::string>::SetCount(
  void* obj,
  const int count
) const
{
  GPG_ASSERT(obj != nullptr);
  GPG_ASSERT(count >= 0);
  if (!obj || count < 0) {
    return;
  }

  const fa::string fill{};
  FastVectorStringResize(&fill, static_cast<unsigned int>(count), obj);
}

namespace gpg
{
  /**
   * Constructs and preregisters startup RTTI descriptor for
   * `gpg::fastvector<moho::math::Vector3<float>>`.
   */
  gpg::RType* preregister_FastVectorVector3fType()
  {
    FastVectorVector3fType* const type = AcquireFastVectorVector3fType();
    gpg::PreRegisterRType(typeid(gpg::fastvector<moho::math::Vector3f>), type);
    return type;
  }

  /**
   * Startup wrapper that preregisters `gpg::fastvector<moho::math::Vector3<float>>`
   * and installs process-exit teardown through `atexit`.
   */
  void register_FastVectorVector3fType()
  {
    (void)preregister_FastVectorVector3fType();
  }
} // namespace gpg

gpg::RFastVectorType<moho::math::Vector3f>::~RFastVectorType() = default;

/**
 * Builds `fastvector<Vector3f>` once and returns it.
 */
const char* gpg::RFastVectorType<moho::math::Vector3f>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("fastvector<%s>", gpg::RTypeOf<moho::math::Vector3f>()->GetName());
  return sName.c_str();
}

/**
 * Returns base lexical text plus reflected vector size for one
 * `fastvector<moho::math::Vector3f>` instance.
 */
fa::string gpg::RFastVectorType<moho::math::Vector3f>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

const gpg::RIndexed* gpg::RFastVectorType<moho::math::Vector3f>::IsIndexed() const
{
  return this;
}

void gpg::RFastVectorType<moho::math::Vector3f>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(gpg::core::FastVectorInline<moho::math::Vector3f>) == 0x10,
    "gpg::core::FastVectorInline<moho::math::Vector3f> is 0x10 bytes on x86"
  );
  size_ = sizeof(gpg::core::FastVectorInline<moho::math::Vector3f>);
  version_ = 1;
  serLoadFunc_ = &LoadFastVectorVector3f;
  serSaveFunc_ = &SaveFastVectorVector3f;
}

gpg::RRef gpg::RFastVectorType<moho::math::Vector3f>::SubscriptIndex(
  void* obj,
  const int ind
) const
{
  GPG_ASSERT(ind >= 0);
  GPG_ASSERT(obj != nullptr);
  if (!obj) {
    gpg::RRef out{};
    out.mType = gpg::RTypeOf<moho::math::Vector3f>();
    out.mObj = nullptr;
    return out;
  }

  auto& elements = *static_cast<gpg::core::FastVectorInline<moho::math::Vector3f>*>(obj);
  GPG_ASSERT(elements.Data() != nullptr);
  GPG_ASSERT(static_cast<std::size_t>(ind) < GetCount(obj));

  gpg::RRef out{};
  out.mType = gpg::RTypeOf<moho::math::Vector3f>();
  if (ind < 0 || !elements.Data() || static_cast<std::size_t>(ind) >= GetCount(obj)) {
    out.mObj = nullptr;
    return out;
  }

  out.mObj = elements.Data() + (static_cast<std::size_t>(ind));
  return out;
}

size_t gpg::RFastVectorType<moho::math::Vector3f>::GetCount(
  void* obj
) const
{
  if (!obj) {
    return 0u;
  }

  const auto& elements = *static_cast<const gpg::core::FastVectorInline<moho::math::Vector3f>*>(obj);
  if (!elements.Data()) {
    return 0u;
  }
  return elements.Size();
}

/**
 * Resizes one reflected `fastvector<moho::math::Vector3f>` lane and zero-fills
 * appended elements.
 */
void gpg::RFastVectorType<moho::math::Vector3f>::SetCount(
  void* obj,
  const int count
) const
{
  GPG_ASSERT(obj != nullptr);
  GPG_ASSERT(count >= 0);
  if (!obj || count < 0) {
    return;
  }

  const moho::math::Vector3f fill{};
  FastVectorVector3fResize(&fill, static_cast<unsigned int>(count), obj);
}

namespace
{
  struct FastVectorUIntReflectionBootstrap
  {
    FastVectorUIntReflectionBootstrap()
    {
      gpg::register_RFastVectorType_uint();
    }
  };

  [[maybe_unused]] FastVectorUIntReflectionBootstrap gFastVectorUIntReflectionBootstrap;

  struct FastVectorFloatReflectionBootstrap
  {
    FastVectorFloatReflectionBootstrap()
    {
      (void)gpg::register_FastVectorFloatType();
    }
  };

  [[maybe_unused]] FastVectorFloatReflectionBootstrap gFastVectorFloatReflectionBootstrap;

  struct FastVectorStringReflectionBootstrap
  {
    FastVectorStringReflectionBootstrap()
    {
      (void)gpg::register_FastVectorStringType();
    }
  };

  [[maybe_unused]] FastVectorStringReflectionBootstrap gFastVectorStringReflectionBootstrap;

  struct FastVectorVector3fReflectionBootstrap
  {
    FastVectorVector3fReflectionBootstrap()
    {
      (void)gpg::register_FastVectorVector3fType();
    }
  };

  [[maybe_unused]] FastVectorVector3fReflectionBootstrap gFastVectorVector3fReflectionBootstrap;

  struct FastVectorSSTIEntityAttachInfoReflectionBootstrap
  {
    FastVectorSSTIEntityAttachInfoReflectionBootstrap()
    {
      (void)gpg::register_FastVectorSSTIEntityAttachInfoType();
    }
  };

  [[maybe_unused]] FastVectorSSTIEntityAttachInfoReflectionBootstrap gFastVectorSSTIEntityAttachInfoReflectionBootstrap;

  struct FastVectorUnitWeaponInfoReflectionBootstrap
  {
    FastVectorUnitWeaponInfoReflectionBootstrap()
    {
      (void)gpg::register_FastVectorUnitWeaponInfoType();
    }
  };

  [[maybe_unused]] FastVectorUnitWeaponInfoReflectionBootstrap gFastVectorUnitWeaponInfoReflectionBootstrap;

  struct FastVectorSOffsetInfoReflectionBootstrap
  {
    FastVectorSOffsetInfoReflectionBootstrap()
    {
      (void)gpg::register_FastVectorSOffsetInfoType();
    }
  };

  [[maybe_unused]] FastVectorSOffsetInfoReflectionBootstrap gFastVectorSOffsetInfoReflectionBootstrap;

  struct FastVectorSAssignedLocInfoReflectionBootstrap
  {
    FastVectorSAssignedLocInfoReflectionBootstrap()
    {
      (void)gpg::register_FastVectorSAssignedLocInfoType();
    }
  };

  [[maybe_unused]] FastVectorSAssignedLocInfoReflectionBootstrap gFastVectorSAssignedLocInfoReflectionBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_FastVectorFloatType_86ef6d,
  gpg::preregister_FastVectorFloatType
)
GPG_PREREGISTER_INIT(
  register_FastVectorFloatType_86ef6d,
  gpg::register_FastVectorFloatType
)
GPG_PREREGISTER_INIT(
  preregister_FastVectorStringType_86ef6d,
  gpg::preregister_FastVectorStringType
)
GPG_PREREGISTER_INIT(
  register_FastVectorStringType_86ef6d,
  gpg::register_FastVectorStringType
)
GPG_PREREGISTER_INIT(
  preregister_FastVectorVector3fType_86ef6d,
  gpg::preregister_FastVectorVector3fType
)
GPG_PREREGISTER_INIT(
  register_FastVectorVector3fType_86ef6d,
  gpg::register_FastVectorVector3fType
)
GPG_PREREGISTER_INIT(
  preregister_FastVectorSSTIEntityAttachInfoType_86ef6d,
  gpg::preregister_FastVectorSSTIEntityAttachInfoType
)
GPG_PREREGISTER_INIT(
  register_FastVectorSSTIEntityAttachInfoType_86ef6d,
  gpg::register_FastVectorSSTIEntityAttachInfoType
)
GPG_PREREGISTER_INIT(
  preregister_FastVectorUnitWeaponInfoType_86ef6d,
  gpg::preregister_FastVectorUnitWeaponInfoType
)
GPG_PREREGISTER_INIT(
  register_FastVectorUnitWeaponInfoType_86ef6d,
  gpg::register_FastVectorUnitWeaponInfoType
)
GPG_PREREGISTER_INIT(
  preregister_FastVectorSOffsetInfoType_86ef6d,
  gpg::preregister_FastVectorSOffsetInfoType
)
GPG_PREREGISTER_INIT(
  register_FastVectorSOffsetInfoType_86ef6d,
  gpg::register_FastVectorSOffsetInfoType
)
GPG_PREREGISTER_INIT(
  preregister_FastVectorSAssignedLocInfoType_86ef6d,
  gpg::preregister_FastVectorSAssignedLocInfoType
)
GPG_PREREGISTER_INIT(
  register_FastVectorSAssignedLocInfoType_86ef6d,
  gpg::register_FastVectorSAssignedLocInfoType
)
