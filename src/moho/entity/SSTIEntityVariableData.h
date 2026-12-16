// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include "platform/FieldOrder.h"
#include "scfa/core/containers/FastVector.h"
#include "scfa/core/reflection/Reflection.h"
#include "moho/entity/EntityAttributes.h"
#include "moho/render/camera/VTransform.h"
#include "moho/math/Vector2.h"
#include "moho/math/Vector3.h"

namespace moho
{
  class CD3DBatchTexture;
  class CSndParams;
  struct RMeshBlueprint;
  struct REntityBlueprint;
  class RScmResource;

  /**
   * The create packet the sim hands to every UI-side entity constructor.
   * `SCreateUnitParams` (SimDriver.h) extends it with the unit constant
   * data, which is why this lives here rather than next to `UserEntity`:
   * both headers already include this one.
   */
  struct SCreateEntityParams
  {
    std::uint32_t mEntityId = 0;
    const REntityBlueprint* mBlueprint = nullptr;
    std::uint32_t mTickCreated = 0;
  };

  /**
   * Attachment entity-id record for `moho::SSTIEntityAttachInfo`, used by
   * `scfa::RRef_SSTIEntityAttachInfo` and the
   * `scfa::fastvector<SSTIEntityAttachInfo>` lane embedded in
   * `SSTIEntityVariableData`. The serializer passes the record address to EntId
   * serialization; the indexed vector uses a four-byte element stride.
   *
   * Resolved: `SSTIEntityAttachInfoSerializer::Deserialize`/`::Serialize` pass
   * this struct's address directly as the object pointer to
   * `scfa::ReadArchive::Read`/`scfa::WriteArchive::Write` against `moho::EntId`'s
   * reflected type -- the whole 4-byte struct IS an `EntId` (the entity this
   * info is attached to). Stored as the raw `std::int32_t` underlying type
   * rather than `moho::EntId` itself to avoid including `Entity.h` here, which
   * already includes this header.
   */
  struct SSTIEntityAttachInfo
  {
    static scfa::RType* sType;
    std::int32_t mAttachedEntityId{};
  };

  enum class EUserEntityVisibilityMode : std::int32_t
  {
    Hidden = 1,
    MapPlayableRect = 2,
    ReconGrid = 4
  };

  inline constexpr std::uint32_t kUserEntityUnderwaterLayerMaskBits = 0x6u;

  /**
   * shape for replicated user-entity variable payload. Constructor/dtor/copy
   * are lifted from:
   */
  struct SSTIEntityVariableData
  {
    static scfa::RType* sType;

    /**
     * Seeds default replicated variable state for new entities.
     */
    SSTIEntityVariableData();

    /// Added in our engine implementation: asks for a payload whose plain fields are left for an
    /// assignment to write.
    struct SUnfilled
    {};
    explicit SSTIEntityVariableData(SUnfilled);

    /**
     * Releases shared refs and frees dynamic aux-value storage.
     */
    ~SSTIEntityVariableData();

    /**
     * Copy-constructs one replicated variable payload, giving the copy its own aux-value buffer. `mAuxValueVector` has
     * one inline element.
     */
    SSTIEntityVariableData(const SSTIEntityVariableData& rhs);

    /**
     * Copies replicated variable payload including aux-value buffer.
     */
    SSTIEntityVariableData& operator=(const SSTIEntityVariableData& rhs);

    /**
     * Copies one variable payload lane from this object into `destination`
     * and returns the destination pointer.
     */
    SSTIEntityVariableData* cpy(SSTIEntityVariableData* destination) const;

    /**
     * Deserializes replicated variable payload lanes using reflection RTTI.
     * Rejects serializer versions older than 2.
     */
    void MemberDeserialize(scfa::ReadArchive* archive, int version);

    /**
     * Serializes replicated variable payload lanes using reflection RTTI.
     * Rejects serializer versions older than 2.
     */
    void MemberSerialize(scfa::WriteArchive* archive, int version);

    [[nodiscard]] bool UsesUnderwaterReconGrid() const noexcept;

    // Changed in our engine implementation (64-bit, platform/FieldOrder.h): every member the short sync record reads
    // (SSTIEntityHotData) in the first 152 bytes. In a unit they then end at the unit's cache line 6, which the
    // field x phase recording (109-mfp) showed only the sync step reading, for the scroll lanes and the
    // attachment-id list: with those moved in front, a step's sync of an unattached entity leaves that line alone.
    SCFA_PACKED_PLACE(ELayer mLayerMask);
    SCFA_PACKED_PLACE(std::uint8_t mUsingAltFootprint);
    SCFA_PACKED_PLACE(std::uint8_t mUsingAltFootprintSecondary);
    SCFA_PACKED_PLACE(std::uint8_t mVisibilityHidden);
    SCFA_PACKED_PLACE(VTransform mCurTransform);
    SCFA_PACKED_PLACE(VTransform mLastTransform);
    SCFA_PACKED_PLACE(std::uint32_t mAttachmentParentRef);
    SCFA_PACKED_PLACE(float mHealth);
    SCFA_PACKED_PLACE(std::shared_ptr<CD3DBatchTexture> mUnderlayTexture);
    SCFA_PACKED_PLACE(const RMeshBlueprint* mMeshBlueprint);
    SCFA_PACKED_PLACE(float mMaxHealth);
    SCFA_PACKED_PLACE(std::uint8_t mIsBeingBuilt);
    SCFA_PACKED_PLACE(std::uint8_t mIsDead);
    SCFA_PACKED_PLACE(std::uint8_t mRequestRefreshUI);
    SCFA_PACKED_PLACE(std::uint8_t mDestroyedByKill);
    SCFA_PACKED_PLACE(float mFractionComplete);
    SCFA_PACKED_PLACE(std::uint8_t pad_00A6_00A7[0x02]);
    SCFA_PACKED_PLACE(float mCurImpactValue);
    SCFA_PACKED_PLACE(EUserEntityVisibilityMode mVisibilityMode);
    SCFA_PACKED_PLACE(std::uint8_t pad_0099_009B[0x03]);
    SCFA_PACKED_PLACE(moho::math::Vector3f mScale);
    SCFA_PACKED_PLACE(moho::math::Vector2f mScrollBeatStart);
    SCFA_PACKED_PLACE(moho::math::Vector2f mScrollBeatEnd);
    SCFA_PACKED_PLACE(std::shared_ptr<RScmResource> mScmResource);
    SCFA_PACKED_PLACE(scfa::fastvector_n<SSTIEntityAttachInfo, 1> mAuxValueVector);
    SCFA_PACKED_PLACE(CSndParams* mAmbientSound);
    SCFA_PACKED_PLACE(CSndParams* mRumbleSound);
    SCFA_RETAIL_PLACE(std::shared_ptr<RScmResource> mScmResource);
    SCFA_RETAIL_PLACE(const RMeshBlueprint* mMeshBlueprint);
    SCFA_RETAIL_PLACE(moho::math::Vector3f mScale);
    SCFA_RETAIL_PLACE(float mHealth);
    SCFA_RETAIL_PLACE(float mMaxHealth);
    SCFA_RETAIL_PLACE(std::uint8_t mIsBeingBuilt);
    SCFA_RETAIL_PLACE(std::uint8_t mIsDead);
    SCFA_RETAIL_PLACE(std::uint8_t mRequestRefreshUI);
    /** Set by `Entity::Kill` so the client can tell a kill from an ordinary death. */
    SCFA_RETAIL_PLACE(std::uint8_t mDestroyedByKill);
    SCFA_RETAIL_PLACE(VTransform mCurTransform);
    SCFA_RETAIL_PLACE(VTransform mLastTransform);
    SCFA_RETAIL_PLACE(float mCurImpactValue);
    SCFA_RETAIL_PLACE(float mFractionComplete);
    SCFA_RETAIL_PLACE(std::uint32_t mAttachmentParentRef);
    SCFA_RETAIL_PLACE(scfa::fastvector_n<SSTIEntityAttachInfo, 1> mAuxValueVector); // one inline attachment id
    /**
     * Texture-scroll UV at the start and at the end of the beat.
     * `UserEntity::GetInterpolatedScroll` renders
     * `start + (end - start) * alpha`, which is why every `Entity` mutator
     * shifts the end lane into the start lane before writing a new end.
     */
    SCFA_RETAIL_PLACE(moho::math::Vector2f mScrollBeatStart);
    SCFA_RETAIL_PLACE(moho::math::Vector2f mScrollBeatEnd);
    SCFA_RETAIL_PLACE(CSndParams* mAmbientSound);
    SCFA_RETAIL_PLACE(CSndParams* mRumbleSound);
    SCFA_RETAIL_PLACE(std::uint8_t mVisibilityHidden);
    SCFA_RETAIL_PLACE(std::uint8_t pad_0099_009B[0x03]);
    SCFA_RETAIL_PLACE(EUserEntityVisibilityMode mVisibilityMode);
    SCFA_RETAIL_PLACE(ELayer mLayerMask);
    SCFA_RETAIL_PLACE(std::uint8_t mUsingAltFootprint);
    SCFA_RETAIL_PLACE(std::uint8_t mUsingAltFootprintSecondary);
    SCFA_RETAIL_PLACE(std::uint8_t pad_00A6_00A7[0x02]);
    SCFA_RETAIL_PLACE(std::shared_ptr<CD3DBatchTexture> mUnderlayTexture);
    EntityAttributes mIntelAttributes;
  };

#if SCFA_ARCH_64BIT
  // The short record's members end at byte 152 (see the 64-bit order above).
  static_assert(offsetof(SSTIEntityVariableData, mScrollBeatEnd) + sizeof(moho::math::Vector2f) == 152);
#endif

#if SCFA_ARCH_64BIT
  /**
   * Added in our engine implementation (sim_SyncEntityDelta, 64-bit): every member of `SSTIEntityVariableData` that
   * its assignment copies, except the seven that change only through the paths that clear
   * `Entity::mEntityColdSent`: the mesh and its blueprint, the underlay texture, the attachment ids, the two sounds
   * and the intel attributes. A record made of the client's copy with these applied over it is the record a whole
   * one would have been.
   */
  struct SSTIEntityHotData
  {
    VTransform mCurTransform;
    VTransform mLastTransform;
    moho::math::Vector3f mScale;
    float mHealth = 0.0f;
    float mMaxHealth = 0.0f;
    float mCurImpactValue = 0.0f;
    float mFractionComplete = 0.0f;
    std::uint32_t mAttachmentParentRef = 0;
    moho::math::Vector2f mScrollBeatStart;
    moho::math::Vector2f mScrollBeatEnd;
    ELayer mLayerMask{};
    EUserEntityVisibilityMode mVisibilityMode{};
    std::uint8_t mIsBeingBuilt = 0;
    std::uint8_t mIsDead = 0;
    std::uint8_t mRequestRefreshUI = 0;
    std::uint8_t mVisibilityHidden = 0;
    std::uint8_t mUsingAltFootprint = 0;
    std::uint8_t mUsingAltFootprintSecondary = 0;
    std::uint8_t mPad00A6[2]{};

    void CaptureFrom(const SSTIEntityVariableData& data) noexcept;
    void ApplyTo(SSTIEntityVariableData& data) const noexcept;
  };
#endif

  class SSTIEntityVariableDataTypeInfo : public scfa::RType
  {
  public:
    ~SSTIEntityVariableDataTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  /**
   * Constructs/preregisters RTTI metadata for `SSTIEntityAttachInfo`.
   */
  [[nodiscard]] scfa::RType* preregister_SSTIEntityAttachInfoTypeInfo();

  /**
   * Constructs/preregisters RTTI metadata for `EntityAttributes`.
   */
  [[nodiscard]] scfa::RType* preregister_EntityAttributesTypeInfo();

  /**
   * Constructs/preregisters RTTI metadata for `SSTIEntityVariableData`.
   */
  [[nodiscard]] scfa::RType* preregister_SSTIEntityVariableDataTypeInfo();
} // namespace moho
