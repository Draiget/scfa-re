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
    std::uint32_t mEntityId = 0;                  // 0x00
    const REntityBlueprint* mBlueprint = nullptr; // 0x04
    std::uint32_t mTickCreated = 0;               // 0x08
  };
  SCFA_LAYOUT_ASSERT(sizeof(SCreateEntityParams) == 0x0C, "SCreateEntityParams size must be 0x0C");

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

  SCFA_LAYOUT_ASSERT(sizeof(SSTIEntityAttachInfo) == 0x04, "SSTIEntityAttachInfo size must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityAttachInfo, mAttachedEntityId) == 0x00,
    "SSTIEntityAttachInfo::mAttachedEntityId offset must be 0x00"
  );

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
    SCFA_RETAIL_PLACE(std::shared_ptr<RScmResource> mScmResource); // 0x00
    SCFA_RETAIL_PLACE(const RMeshBlueprint* mMeshBlueprint);       // 0x08
    SCFA_RETAIL_PLACE(moho::math::Vector3f mScale);                // 0x0C
    SCFA_RETAIL_PLACE(float mHealth);                              // 0x18
    SCFA_RETAIL_PLACE(float mMaxHealth);                           // 0x1C
    SCFA_RETAIL_PLACE(std::uint8_t mIsBeingBuilt);                 // 0x20
    SCFA_RETAIL_PLACE(std::uint8_t mIsDead);                       // 0x21
    SCFA_RETAIL_PLACE(std::uint8_t mRequestRefreshUI);             // 0x22
    /** Set by `Entity::Kill` so the client can tell a kill from an ordinary death. */
    SCFA_RETAIL_PLACE(std::uint8_t mDestroyedByKill);                              // 0x23
    SCFA_RETAIL_PLACE(VTransform mCurTransform);                                   // 0x24
    SCFA_RETAIL_PLACE(VTransform mLastTransform);                                  // 0x40
    SCFA_RETAIL_PLACE(float mCurImpactValue);                                      // 0x5C
    SCFA_RETAIL_PLACE(float mFractionComplete);                                    // 0x60
    SCFA_RETAIL_PLACE(std::uint32_t mAttachmentParentRef);                         // 0x64
    SCFA_RETAIL_PLACE(scfa::fastvector_n<SSTIEntityAttachInfo, 1> mAuxValueVector); // 0x68, one inline attachment id
    /**
     * Texture-scroll UV at the start and at the end of the beat.
     * `UserEntity::GetInterpolatedScroll` renders
     * `start + (end - start) * alpha`, which is why every `Entity` mutator
     * shifts the end lane into the start lane before writing a new end.
     */
    SCFA_RETAIL_PLACE(moho::math::Vector2f mScrollBeatStart); // 0x80
    SCFA_RETAIL_PLACE(moho::math::Vector2f mScrollBeatEnd);   // 0x88
    SCFA_RETAIL_PLACE(CSndParams* mAmbientSound);      // 0x90
    SCFA_RETAIL_PLACE(CSndParams* mRumbleSound);       // 0x94
    SCFA_RETAIL_PLACE(std::uint8_t mVisibilityHidden); // 0x98
    SCFA_RETAIL_PLACE(std::uint8_t pad_0099_009B[0x03]);
    SCFA_RETAIL_PLACE(EUserEntityVisibilityMode mVisibilityMode); // 0x9C
    SCFA_RETAIL_PLACE(ELayer mLayerMask);                         // 0xA0
    SCFA_RETAIL_PLACE(std::uint8_t mUsingAltFootprint);           // 0xA4
    SCFA_RETAIL_PLACE(std::uint8_t mUsingAltFootprintSecondary);  // 0xA5
    SCFA_RETAIL_PLACE(std::uint8_t pad_00A6_00A7[0x02]);
    SCFA_RETAIL_PLACE(std::shared_ptr<CD3DBatchTexture> mUnderlayTexture); // 0xA8
    EntityAttributes mIntelAttributes;                    // 0xB0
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

  SCFA_LAYOUT_ASSERT(sizeof(SSTIIntelAttributes) == 0x20, "SSTIIntelAttributes size must be 0x20");
  SCFA_LAYOUT_ASSERT(sizeof(EUserEntityVisibilityMode) == 0x04, "EUserEntityVisibilityMode size must be 0x04");

  SCFA_LAYOUT_ASSERT(
    offsetof(decltype(SSTIEntityVariableData::mAuxValueVector), inlineVec_) == 0x10,
    "Entity attachment vector inline storage offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    sizeof(decltype(SSTIEntityVariableData::mAuxValueVector)) == 0x18,
    "Entity attachment vector size must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mScmResource) == 0x00,
    "SSTIEntityVariableData::mScmResource offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mMeshBlueprint) == 0x08,
    "SSTIEntityVariableData::mMeshBlueprint offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mScale) == 0x0C,
    "SSTIEntityVariableData::mScale offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mHealth) == 0x18,
    "SSTIEntityVariableData::mHealth offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mMaxHealth) == 0x1C,
    "SSTIEntityVariableData::mMaxHealth offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mIsBeingBuilt) == 0x20,
    "SSTIEntityVariableData::mIsBeingBuilt offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mIsDead) == 0x21,
    "SSTIEntityVariableData::mIsDead offset must be 0x21"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mRequestRefreshUI) == 0x22,
    "SSTIEntityVariableData::mRequestRefreshUI offset must be 0x22"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mDestroyedByKill) == 0x23,
    "SSTIEntityVariableData::mDestroyedByKill offset must be 0x23"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mCurTransform) == 0x24,
    "SSTIEntityVariableData::mCurTransform offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mLastTransform) == 0x40,
    "SSTIEntityVariableData::mLastTransform offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mCurImpactValue) == 0x5C,
    "SSTIEntityVariableData::mCurImpactValue offset must be 0x5C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mFractionComplete) == 0x60,
    "SSTIEntityVariableData::mFractionComplete offset must be 0x60"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mAttachmentParentRef) == 0x64,
    "SSTIEntityVariableData::mAttachmentParentRef offset must be 0x64"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mAuxValueVector) == 0x68,
    "SSTIEntityVariableData::mAuxValueVector offset must be 0x68"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mScrollBeatStart) == 0x80,
    "SSTIEntityVariableData::mScrollBeatStart offset must be 0x80"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mScrollBeatEnd) == 0x88,
    "SSTIEntityVariableData::mScrollBeatEnd offset must be 0x88"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mAmbientSound) == 0x90,
    "SSTIEntityVariableData::mAmbientSound offset must be 0x90"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mRumbleSound) == 0x94,
    "SSTIEntityVariableData::mRumbleSound offset must be 0x94"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mVisibilityHidden) == 0x98,
    "SSTIEntityVariableData::mVisibilityHidden offset must be 0x98"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mVisibilityMode) == 0x9C,
    "SSTIEntityVariableData::mVisibilityMode offset must be 0x9C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mLayerMask) == 0xA0,
    "SSTIEntityVariableData::mLayerMask offset must be 0xA0"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mUsingAltFootprint) == 0xA4,
    "SSTIEntityVariableData::mUsingAltFootprint offset must be 0xA4"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mUnderlayTexture) == 0xA8,
    "SSTIEntityVariableData::mUnderlayTexture offset must be 0xA8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTIEntityVariableData, mIntelAttributes) == 0xB0,
    "SSTIEntityVariableData::mIntelAttributes offset must be 0xB0"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SSTIEntityVariableData) == 0xD0, "SSTIEntityVariableData size must be 0xD0");
  SCFA_LAYOUT_ASSERT(
    sizeof(SSTIEntityVariableDataTypeInfo) == 0x64,
    "SSTIEntityVariableDataTypeInfo size must be 0x64"
  );
} // namespace moho
