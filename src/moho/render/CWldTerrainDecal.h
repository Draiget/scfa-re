// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include "legacy/containers/String.h"
#include "moho/math/VMatrix4.h"
#include "moho/mesh/Mesh.h"
#include "moho/misc/CountedObject.h"
#include "moho/misc/WeakObject.h"
#include "moho/render/CWldTerrainDecalTYPETypeInfo.h"
#include "moho/math/Vector2.h"
#include "moho/math/Vector3.h"

namespace moho
{
  class ID3DTextureSheet;
  class IWldTerrainRes;
} // namespace moho

namespace scfa
{
  class BinaryReader;
  class BinaryWriter;
} // namespace scfa

namespace moho
{

  /**
   * Terrain-decal base object from the Moho render runtime.
   *
   * The `WeakObject` base is what every observer of a decal binds to: RTTI
   * lists it at `mdisp=4`, which is where a polymorphic class puts its first
   * non-polymorphic base, and the holders (`SelectionDragger3D`'s two highlight
   * lanes, `ScriptedDecal`'s decal lane) all decode it with the `slot - 4`
   * downcast `moho::WeakPtr<T>` emits. Because the manager owns decals and
   * hands them out, that weak head is how `~CWldTerrainDecal` blanks the
   * observers it leaves behind.
   */
  class CWldTerrainDecal : public WeakObject
  {
  public:
    /**
     * Resolves one decal type enum from the static decal-type descriptor table
     * and warns when the descriptor text is unknown.
     */
    [[nodiscard]] static EWldTerrainDecalType LookupDecalType(const fa::string& typeDescription);

    struct Quad
    {
      moho::math::Vector3f mCorner0; // +0x00
      moho::math::Vector3f mCorner1; // +0x0C
      moho::math::Vector3f mCorner2; // +0x18
      moho::math::Vector3f mCorner3; // +0x24
    };

    /**
     * Seeds the terrain-decal defaults, registers the decal into the spatial
     * database, and initializes the default scale/position/orientation lanes.
     */
    CWldTerrainDecal(SpatialDB<CWldTerrainDecal>* spatialDbOwner, IWldTerrainRes* terrainRes);

    /**
     * Releases the counted runtime reference lanes and clears spatial-db
     * registration before object teardown.
     */
    virtual ~CWldTerrainDecal();

    void DecalSave(scfa::BinaryWriter& writer);

    /**
     * Inverse of DecalSave: reads index/type, a per-slot name count with each name deserialized and applied via
     * SetName, then scale/position/orientation vectors, cutoff lanes, and the terminal runtime token.
     */
    void DecalLoad(scfa::BinaryReader& reader);

    /**
     * Updates the decal's named texture lanes and per-slot name metadata.
     */
    virtual void SetName(const fa::string& name, int slot);

    /**
     * Updates world scale and immediately refreshes derived bounds/transforms.
     */
    void SetScale(const moho::math::Vector3f& scale);

    /**
     * Updates world position and immediately refreshes derived bounds/transforms.
     */
    void SetPosition(const moho::math::Vector3f& position);

    /**
     * Updates orientation euler lanes and immediately refreshes derived transforms.
     */
    void SetOrientation(const moho::math::Vector3f& orientation);

    /**
     * Stores orientation/position/scale lanes in one pass, then refreshes decal state.
     */
    void SetParameters(
      const moho::math::Vector3f& orientation,
      const moho::math::Vector3f& position,
      const moho::math::Vector3f& scale
    );

    /**
     * Resolves one animated decal texture lane by slot using frame phase `(frameSeed + phaseOffset) * mFadeDistance *
     * 0.1 + mUnknown94`, and returns one retained texture-sheet handle.
     */
    [[nodiscard]] std::shared_ptr<ID3DTextureSheet> GetTexture(int slot, float phaseOffset, int frameSeed) const;

    /**
     * Projects one decal corner in world space.
     */
    virtual moho::math::Vector2f ComputeCorner(const moho::math::Vector2f& corner) const;

    /**
     * Toggles flatness optimization for this decal lane.
     */
    virtual void EnableFlatOptimization(bool enabled);

    /**
     * Evaluates whether one quad is flat enough to keep the current LOD.
     */
    virtual bool ComputeFlatness(Quad& quad);

    /**
     * Computes the distance-based cutoff LOD for the decal.
     */
    virtual float ComputeCutoffLOD(float distance) const;
    /**
     * Computes distance-fade alpha against either near-cutoff or far-cutoff
     * lanes using `ren_DecalFadeFraction`.
     */
    [[nodiscard]] float GetLODAlpha(float distance) const;

    /**
     * Stores one explicit cutoff-lod scalar and updates spatial-db dissolve sort key.
     */
    void SetCutoffLOD(float cutoffLod);

    /**
     * Advances runtime decal state for the current frame.
     */
    virtual void Update();

    static fa::string sTypeDesc[10];

  public:
    // +0x04 is the `WeakObject` base's `weakLinkHead_`.
    IWldTerrainRes* mTerrainRes;             // +0x08
    SpatialDBEntry<CWldTerrainDecal> mEntry; // +0x0C
    std::uint32_t mVecIndex;                 // +0x14
    std::int32_t mIndex;                     // +0x18
    EWldTerrainDecalType mType;              // +0x1C
    /// Graphics-fidelity band this decal belongs to. A full dword, whose
    /// default is likewise 1.
    std::int32_t mFidelity;    // +0x20
    fa::string mNames[2];      // +0x24
    moho::math::Vector3f mScale;       // +0x5C
    moho::math::Vector3f mPosition;    // +0x68
    moho::math::Vector3f mOrientation; // +0x74
    float mCutoffLOD;          // +0x80
    float mNearCutoff;         // +0x84
    std::int32_t mRemoveTick;  // +0x88
    float mCurrentAlpha;       // +0x8C
    float mFadeDistance;       // +0x90
    float mUnknown94;          // +0x94
    std::int32_t mDecalHandle; // +0x98
    /// Owning army, or -1 for a decal that came off the map rather than out of
    /// the sim. `CDecalManager::AddDecals` copies `SDecalInfo::mArmy` here, and
    /// the constructor seeds -1.
    std::int32_t mArmy;                         // +0x9C
    std::uint8_t mUnknownA0;                    // +0xA0
    std::uint8_t mPadA1_A3[0x03];               // +0xA1
    CountedPtr<CountedObject> mResourceRefs[2]; // +0xA4
    VMatrix4 mTexMatrix;                        // +0xAC
    VMatrix4 mTangentMatrix;                    // +0xEC
    float mBoundsMinX;                          // +0x12C
    float mBoundsMinZ;                          // +0x130
    float mBoundsMaxX;                          // +0x134
    float mBoundsMaxZ;                          // +0x138
    std::uint8_t mFlatOptimizationEnabled;      // +0x13C
    std::uint8_t mFlatnessCacheValid;           // +0x13D
    std::uint8_t mCachedFlatResult;             // +0x13E
    std::uint8_t mPad13F;                       // +0x13F
    Quad mCachedFlatQuad;                       // +0x140
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mTerrainRes) == 0x08,
    "CWldTerrainDecal::mTerrainRes offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CWldTerrainDecal, mEntry) == 0x0C, "CWldTerrainDecal::mEntry offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(CWldTerrainDecal, mVecIndex) == 0x14, "CWldTerrainDecal::mVecIndex offset must be 0x14");
  SCFA_LAYOUT_ASSERT(offsetof(CWldTerrainDecal, mIndex) == 0x18, "CWldTerrainDecal::mIndex offset must be 0x18");
  SCFA_LAYOUT_ASSERT(offsetof(CWldTerrainDecal, mType) == 0x1C, "CWldTerrainDecal::mType offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(CWldTerrainDecal, mFidelity) == 0x20, "CWldTerrainDecal::mFidelity offset must be 0x20");
  SCFA_LAYOUT_ASSERT(offsetof(CWldTerrainDecal, mNames) == 0x24, "CWldTerrainDecal::mNames offset must be 0x24");
  SCFA_LAYOUT_ASSERT(offsetof(CWldTerrainDecal, mScale) == 0x5C, "CWldTerrainDecal::mScale offset must be 0x5C");
  SCFA_LAYOUT_ASSERT(offsetof(CWldTerrainDecal, mPosition) == 0x68, "CWldTerrainDecal::mPosition offset must be 0x68");
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mOrientation) == 0x74,
    "CWldTerrainDecal::mOrientation offset must be 0x74"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mCutoffLOD) == 0x80,
    "CWldTerrainDecal::mCutoffLOD offset must be 0x80"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mNearCutoff) == 0x84,
    "CWldTerrainDecal::mNearCutoff offset must be 0x84"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mRemoveTick) == 0x88,
    "CWldTerrainDecal::mRemoveTick offset must be 0x88"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mCurrentAlpha) == 0x8C,
    "CWldTerrainDecal::mCurrentAlpha offset must be 0x8C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mFadeDistance) == 0x90,
    "CWldTerrainDecal::mFadeDistance offset must be 0x90"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mUnknown94) == 0x94,
    "CWldTerrainDecal::mUnknown94 offset must be 0x94"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mDecalHandle) == 0x98,
    "CWldTerrainDecal::mDecalHandle offset must be 0x98"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CWldTerrainDecal, mArmy) == 0x9C, "CWldTerrainDecal::mArmy offset must be 0x9C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mUnknownA0) == 0xA0,
    "CWldTerrainDecal::mUnknownA0 offset must be 0xA0"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mResourceRefs) == 0xA4,
    "CWldTerrainDecal::mResourceRefs offset must be 0xA4"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mTexMatrix) == 0xAC,
    "CWldTerrainDecal::mTexMatrix offset must be 0xAC"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mTangentMatrix) == 0xEC,
    "CWldTerrainDecal::mTangentMatrix offset must be 0xEC"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mBoundsMinX) == 0x12C,
    "CWldTerrainDecal::mBoundsMinX offset must be 0x12C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mBoundsMinZ) == 0x130,
    "CWldTerrainDecal::mBoundsMinZ offset must be 0x130"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mBoundsMaxX) == 0x134,
    "CWldTerrainDecal::mBoundsMaxX offset must be 0x134"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mBoundsMaxZ) == 0x138,
    "CWldTerrainDecal::mBoundsMaxZ offset must be 0x138"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mFlatOptimizationEnabled) == 0x13C,
    "CWldTerrainDecal::mFlatOptimizationEnabled offset must be 0x13C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mFlatnessCacheValid) == 0x13D,
    "CWldTerrainDecal::mFlatnessCacheValid offset must be 0x13D"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mCachedFlatResult) == 0x13E,
    "CWldTerrainDecal::mCachedFlatResult offset must be 0x13E"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldTerrainDecal, mCachedFlatQuad) == 0x140,
    "CWldTerrainDecal::mCachedFlatQuad offset must be 0x140"
  );

  SCFA_LAYOUT_ASSERT(sizeof(CWldTerrainDecal::Quad) == 0x30, "CWldTerrainDecal::Quad size must be 0x30");
  SCFA_LAYOUT_ASSERT(sizeof(CountedPtr<CountedObject>) == 0x04, "CountedPtr<CountedObject> size must be 0x04");
  SCFA_LAYOUT_ASSERT(sizeof(CWldTerrainDecal) == 0x170, "CWldTerrainDecal size must be 0x170");
} // namespace moho
