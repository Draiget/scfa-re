// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "RMeshBlueprintLODTypeInfo.h"

#include <cstdlib>
#include <limits>
#include <new>
#include <stdexcept>
#include <typeinfo>

#include "gpg/core/containers/String.h"
#include "legacy/containers/Vector.h"
#include "moho/resource/blueprints/RMeshBlueprint.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::RMeshBlueprintLODTypeInfo;
  using LODVector = fa::vector<moho::RMeshBlueprintLOD>;

  class VectorTypeInfo final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~VectorTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;
    /**
     * Returns base lexical text plus reflected vector size for one
     * `fa::vector<moho::RMeshBlueprintLOD>` instance.
     */
    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;
    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;
    void Init() override;
    static void SerLoad(gpg::ReadArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);
    static void SerSave(gpg::WriteArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);
    gpg::RRef SubscriptIndex(void* obj, int ind) const override;
    size_t GetCount(void* obj) const override;
    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(VectorTypeInfo) == 0x68, "VectorTypeInfo size must be 0x68");

  /**
   * Builds one `gpg::RRef` lane for an `RMeshBlueprintLOD*` and writes it
   * into caller-provided storage.
   */
  [[nodiscard]] gpg::RRef* BuildMeshBlueprintLodRef(
    gpg::RRef* const out,
    moho::RMeshBlueprintLOD* const object
  )
  {
    GPG_ASSERT(out != nullptr);
    if (!out) {
      return nullptr;
    }

    gpg::RRef temp{};
    temp = gpg::MakeRRef<moho::RMeshBlueprintLOD>(object);
    out->mObj = temp.mObj;
    out->mType = temp.mType;
    return out;
  }

  VectorTypeInfo::~VectorTypeInfo() = default;

  /**
   * Builds and caches lexical reflection name `vector<element>` for
   * `fa::vector<moho::RMeshBlueprintLOD>`.
   */
  const char* VectorTypeInfo::GetName() const
  {
    static fa::string cachedName{};
    if (cachedName.empty()) {
      const gpg::RType* const elementType = gpg::RTypeOf<moho::RMeshBlueprintLOD>();
      const char* const elementName = elementType ? elementType->GetName() : "RMeshBlueprintLOD";
      cachedName = gpg::STR_Printf("vector<%s>", elementName);
    }
    return cachedName.c_str();
  }

  /**
   * Returns base lexical text plus reflected vector size for one
   * `fa::vector<moho::RMeshBlueprintLOD>` instance.
   */
  fa::string VectorTypeInfo::GetLexical(
    const gpg::RRef& ref
  ) const
  {
    const fa::string base = gpg::RType::GetLexical(ref);
    return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
  }

  const gpg::RIndexed* VectorTypeInfo::IsIndexed() const
  {
    return this;
  }

  void VectorTypeInfo::Init()
  {
    size_ = sizeof(LODVector);
    version_ = 1;
    serLoadFunc_ = &VectorTypeInfo::SerLoad;
    serSaveFunc_ = &VectorTypeInfo::SerSave;
  }

  void AppendLoadedMeshBlueprintLod(LODVector& storage, const moho::RMeshBlueprintLOD& element);

  /**
   * Ensures one `vector<RMeshBlueprintLOD>` has capacity for at least
   * `requestedCount` elements and returns previous capacity.
   */
  unsigned int EnsureMeshBlueprintLodVectorCapacity(
    LODVector& storage,
    const unsigned int requestedCount
  )
  {
    constexpr unsigned int kLegacyMaxCount = 0x1414141u;
    if (requestedCount > kLegacyMaxCount) {
      throw std::length_error("vector<T> too long");
    }

    const unsigned int previousCapacity = static_cast<unsigned int>(storage.capacity());
    if (previousCapacity < requestedCount) {
      storage.reserve(static_cast<std::size_t>(requestedCount));
    }
    return previousCapacity;
  }

  /**
   * Deserializes one `vector<RMeshBlueprintLOD>` payload and replaces destination
   * storage in one assignment.
   */
  void VectorTypeInfo::SerLoad(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const
  )
  {
    auto* const storage = static_cast<LODVector*>(objectPtr);
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    unsigned int count = 0;
    archive->ReadUInt(&count);

    LODVector loaded{};
    (void)EnsureMeshBlueprintLodVectorCapacity(loaded, count);

    gpg::RType* const elementType = gpg::RTypeOf<moho::RMeshBlueprintLOD>();
    GPG_ASSERT(elementType != nullptr);
    if (!elementType) {
      *storage = loaded;
      return;
    }

    const gpg::RRef emptyOwner{};
    for (unsigned int i = 0; i < count; ++i) {
      moho::RMeshBlueprintLOD element{};
      archive->Read(elementType, &element, emptyOwner);
      AppendLoadedMeshBlueprintLod(loaded, element);
    }

    *storage = loaded;
  }

  /**
   * Appends one deserialized `RMeshBlueprintLOD` element into the destination
   * vector, preserving the legacy append-and-grow lane used by `SerLoad`.
   */
  void AppendLoadedMeshBlueprintLod(
    LODVector& storage,
    const moho::RMeshBlueprintLOD& element
  )
  {
    storage.push_back(element);
  }

  /**
   * Serializes one `vector<RMeshBlueprintLOD>` payload element-by-element.
   */
  void VectorTypeInfo::SerSave(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const ownerRef
  )
  {
    const auto* const storage = static_cast<const LODVector*>(objectPtr);
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(storage != nullptr);
    if (!archive || !storage) {
      return;
    }

    const unsigned int count = static_cast<unsigned int>(storage->size());
    archive->WriteUInt(count);
    if (count == 0u) {
      return;
    }

    gpg::RType* const elementType = gpg::RTypeOf<moho::RMeshBlueprintLOD>();
    GPG_ASSERT(elementType != nullptr);
    if (!elementType) {
      return;
    }

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      archive->Write(elementType, &(*storage)[static_cast<std::size_t>(i)], owner);
    }
  }

  gpg::RRef VectorTypeInfo::SubscriptIndex(
    void* const obj,
    const int ind
  ) const
  {
    gpg::RRef out{};
    out.mType = gpg::RTypeOf<moho::RMeshBlueprintLOD>();
    out.mObj = nullptr;

    auto* const storage = static_cast<LODVector*>(obj);
    if (storage == nullptr || ind < 0 || static_cast<std::size_t>(ind) >= storage->size()) {
      return out;
    }

    (void)BuildMeshBlueprintLodRef(&out, &(*storage)[static_cast<std::size_t>(ind)]);
    return out;
  }

  size_t VectorTypeInfo::GetCount(
    void* const obj
  ) const
  {
    const auto* const storage = static_cast<const LODVector*>(obj);
    return storage ? storage->size() : 0u;
  }

  void VectorTypeInfo::SetCount(
    void* const obj,
    const int count
  ) const
  {
    if (obj == nullptr || count < 0) {
      return;
    }

    static_cast<LODVector*>(obj)->resize(static_cast<std::size_t>(count));
  }

  [[nodiscard]] TypeInfo& AcquireRMeshBlueprintLODTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] VectorTypeInfo& AcquireRMeshBlueprintLODVectorType()
  {
    static VectorTypeInfo sInstance;
    return sInstance;
  }

  struct RMeshBlueprintLODTypeInfoBootstrap
  {
    RMeshBlueprintLODTypeInfoBootstrap()
    {
      (void)moho::register_RMeshBlueprintLODTypeInfo();
      (void)moho::register_VectorRMeshBlueprintLODType();
    }
  };

  RMeshBlueprintLODTypeInfoBootstrap gRMeshBlueprintLODTypeInfoBootstrap;
} // namespace

namespace moho
{
  /**
   * Constructs and preregisters the reflection descriptor for
   * `RMeshBlueprintLOD`.
   */
  RMeshBlueprintLODTypeInfo::RMeshBlueprintLODTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(RMeshBlueprintLOD), this);
  }

  RMeshBlueprintLODTypeInfo::~RMeshBlueprintLODTypeInfo() = default;

  const char* RMeshBlueprintLODTypeInfo::GetName() const
  {
    return "RMeshBlueprintLOD";
  }

  /**
   * Publishes reflected LOD field metadata with version/descriptions.
   */
  void RMeshBlueprintLODTypeInfo::AddFields(
    gpg::RType* const typeInfo
  )
  {
    typeInfo->AddField<fa::string>(
      "MeshName", offsetof(RMeshBlueprintLOD, mMeshName), 3, "Name of mesh to use for this LOD"
    );
    typeInfo->AddField<fa::string>(
      "AlbedoName", offsetof(RMeshBlueprintLOD, mAlbedoName), 3, "Name of the albedo to use for this LOD"
    );
    typeInfo->AddField<fa::string>(
      "NormalsName", offsetof(RMeshBlueprintLOD, mNormalsName), 3, "Name of the normal map to use for this LOD"
    );
    typeInfo->AddField<fa::string>(
      "SpecularName", offsetof(RMeshBlueprintLOD, mSpecularName), 3, "Name of the specular map to use for this LOD"
    );
    typeInfo->AddField<fa::string>(
      "LookupName", offsetof(RMeshBlueprintLOD, mLookupName), 3, "Name of the lookup map to use for this LOD"
    );
    typeInfo->AddField<fa::string>(
      "SecondaryName", offsetof(RMeshBlueprintLOD, mSecondaryName), 3, "Name of the secondary map to use for this LOD"
    );
    typeInfo->AddField<fa::string>(
      "ShaderName", offsetof(RMeshBlueprintLOD, mShaderName), 3, "Name of the shader group to use for this LOD"
    );
    typeInfo->AddField<float>(
      "LODCutoff", offsetof(RMeshBlueprintLOD, mLodCutoff), 3, "Zoom level at which this guy starts fading out"
    );
    typeInfo->AddField<bool>(
      "Scrolling", offsetof(RMeshBlueprintLOD, mScrolling), 3, "True if this requires texture scrolling in the shader"
    );
    typeInfo->AddField<bool>(
      "Occlude",
      offsetof(RMeshBlueprintLOD, mOcclude),
      3,
      "True if this may occlude other meshes (for silhouette generation)"
    );
    typeInfo->AddField<bool>(
      "Silhouette",
      offsetof(RMeshBlueprintLOD, mSilhouette),
      3,
      "True if this can generate a silhouette if blocked by an occluder"
    );
  }

  /**
   * Sets `RMeshBlueprintLOD` size, initializes base reflection state,
   * publishes LOD field descriptors, and finalizes the descriptor.
   */
  void RMeshBlueprintLODTypeInfo::Init()
  {
    size_ = sizeof(RMeshBlueprintLOD);
    gpg::RType::Init();
    AddFields(this);
    Finish();
  }

  /**
   * Materializes and startup-registers `RMeshBlueprintLODTypeInfo`, then
   * installs process-exit cleanup.
   */
  void register_RMeshBlueprintLODTypeInfo()
  {
    (void)AcquireRMeshBlueprintLODTypeInfo();
  }

  /**
   * Constructs/preregisters RTTI for `fa::vector<RMeshBlueprintLOD>`.
   */
  gpg::RType* preregister_VectorRMeshBlueprintLODType()
  {
    auto* const typeInfo = &AcquireRMeshBlueprintLODVectorType();
    gpg::PreRegisterRType(typeid(fa::vector<RMeshBlueprintLOD>), typeInfo);
    return typeInfo;
  }

  /**
   * Registers `vector<RMeshBlueprintLOD>` reflection and installs process-exit
   * teardown.
   */
  void register_VectorRMeshBlueprintLODType()
  {
    (void)preregister_VectorRMeshBlueprintLODType();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_RMeshBlueprintLODTypeInfo_8ee506,
  moho::register_RMeshBlueprintLODTypeInfo
)

GPG_PREREGISTER_INIT(
  preregister_VectorRMeshBlueprintLODType_8ee506,
  moho::preregister_VectorRMeshBlueprintLODType
)
GPG_PREREGISTER_INIT(
  register_VectorRMeshBlueprintLODType_8ee506,
  moho::register_VectorRMeshBlueprintLODType
)
