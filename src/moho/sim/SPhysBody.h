// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"
#include <cstddef>

#include "scfa/core/containers/FastVector.h"
#include "scfa/core/reflection/Reflection.h"
#include "moho/sim/SPhysConstants.h"
#include "moho/math/Quaternion.h"
#include "moho/math/Vector3.h"

namespace scfa
{
  class ReadArchive;
  class RRef;
  class SerConstructResult;
  class SerSaveConstructArgsResult;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class VTransform;

  /**
   * One world-space ground-penetration sample: the contact point plus the
   * terrain elevation sampled under it. Produced by
   * `CUnitMotion::HandleGroundCollision` (per-sphere terrain overlap check)
   * and consumed by `SPhysBody::ApplyGroundCollisionResponse`.
   */
  struct GroundPenetrationSample
  {
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    float terrainElevation; // +0x0C
  };
  SCFA_LAYOUT_ASSERT(sizeof(GroundPenetrationSample) == 0x10, "GroundPenetrationSample size must be 0x10");

  /**
   * Address owner:
   *
   * Packs mass, inertia-tensor, and collision-offset lanes used to construct
   * one `SPhysBody`.
   */
  struct SPhysBodyParams
  {
    float mass;                 // +0x00
    moho::math::Vector3f inertiaTensor;   // +0x04
    moho::math::Vector3f collisionOffset; // +0x10
  };

  SCFA_LAYOUT_ASSERT(offsetof(SPhysBodyParams, mass) == 0x00, "SPhysBodyParams::mass offset must be 0x00");
  SCFA_LAYOUT_ASSERT(
    offsetof(SPhysBodyParams, inertiaTensor) == 0x04,
    "SPhysBodyParams::inertiaTensor offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SPhysBodyParams, collisionOffset) == 0x10,
    "SPhysBodyParams::collisionOffset offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SPhysBodyParams) == 0x1C, "SPhysBodyParams size must be 0x1C");

  /**
   * Address evidence:
   */
  struct SPhysBody
  {
    SCFA_TYPE_POOLED(
      SPhysBody
    ) // Added in our engine implementation (sim_TypePools): its own dense pool

    /**
     * Saves this object's members.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Loads this object's members.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    static scfa::RType* sType;

    SPhysBody() = default;

    /**
     * Reads the owning constants and builds a default body on them for an archive load, handed back unowned. Inlined
     * into `SerConstructHelper<SPhysBody>::Construct`.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Saves the owning constants unowned.
     */
    void MemberSaveConstructArgs(
      scfa::WriteArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerSaveConstructArgsResult& result
    );

    /**
     * Returns cached reflected type metadata for `SPhysBody`, resolving it
     * through RTTI lookup on first use.
     */
    [[nodiscard]] static scfa::RType* StaticGetClass();

    /**
     * Initializes one physics body from constants pointer + physical params,
     * seeding identity/default kinematic lanes before inverse-inertia setup.
     */
    SPhysBody(SPhysConstants* constants, const SPhysBodyParams& params);

    SPhysConstants* mConstants;    // +0x00
    float mMass;                   // +0x04
    moho::math::Vector3f mInvInertiaTensor; // +0x08
    moho::math::Vector3f mCollisionOffset;  // +0x14
    moho::math::Vector3f mPos;              // +0x20
    moho::math::Quaternionf mOrientation;   // +0x2C
    moho::math::Vector3f mVelocity;         // +0x3C
    moho::math::Vector3f mWorldImpulse;     // +0x48

    /**
     * Projects world impulse into body-axis space with inverse-inertia scaling,
     * then reconstructs the resulting world impulse vector.
     */
    moho::math::Vector3f* GetImpulse(moho::math::Vector3f* out) const;

    /**
     * Rotates one local impulse and local-application point into world space, updates linear velocity by inverse-mass
     * scaling, and accumulates angular world impulse via the position/impulse cross product.
     */
    void AddLocalImpulse(const moho::math::Vector3f& localImpulse, const moho::math::Vector3f& localPoint);

    /**
     * Copies orientation from transform input, rotates `mCollisionOffset`, and
     * stores world-space position as `rotatedOffset + transform.pos_`.
     */
    void SetTransform(const VTransform& transform);

    /**
     * One explicit-Euler free-fall step: accumulates `force/mass + mConstants ->mGravity` into `mVelocity` over `dt`,
     * midpoint-integrates `mPos` from the old/new velocity average.
     */
    void IntegrateFreefallStep(const moho::math::Vector3f& force, float dt, const moho::math::Vector3f& angularImpulse);

    /**
     * Accumulates `angularImpulse * dt` into `mWorldImpulse`, rotates the midpoint-averaged accumulated impulse into
     * body-local space, scales it by `mInvInertiaTensor`, converts the result to a delta rotation.
     */
    void IntegrateAngularImpulse(const moho::math::Vector3f& angularImpulse, float dt);
  };

  /**
   * Writes one `VTransform` view from body state by copying orientation and
   * backing out world position from rotated collision-offset.
   */
  VTransform* BuildTransformFromSPhysBody(VTransform* outTransform, const SPhysBody* body);

  SCFA_LAYOUT_ASSERT(offsetof(SPhysBody, mConstants) == 0x00, "SPhysBody::mConstants offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SPhysBody, mMass) == 0x04, "SPhysBody::mMass offset must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(SPhysBody, mInvInertiaTensor) == 0x08,
    "SPhysBody::mInvInertiaTensor offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SPhysBody, mCollisionOffset) == 0x14, "SPhysBody::mCollisionOffset offset must be 0x14");
  SCFA_LAYOUT_ASSERT(offsetof(SPhysBody, mPos) == 0x20, "SPhysBody::mPos offset must be 0x20");
  SCFA_LAYOUT_ASSERT(offsetof(SPhysBody, mOrientation) == 0x2C, "SPhysBody::mOrientation offset must be 0x2C");
  SCFA_LAYOUT_ASSERT(offsetof(SPhysBody, mVelocity) == 0x3C, "SPhysBody::mVelocity offset must be 0x3C");
  SCFA_LAYOUT_ASSERT(offsetof(SPhysBody, mWorldImpulse) == 0x48, "SPhysBody::mWorldImpulse offset must be 0x48");
  SCFA_LAYOUT_ASSERT(sizeof(SPhysBody) == 0x54, "SPhysBody size must be 0x54");

  class SPhysBodyTypeInfo final : public scfa::RType
  {
  public:
    SPhysBodyTypeInfo();

    ~SPhysBodyTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SPhysBodyTypeInfo) == 0x64, "SPhysBodyTypeInfo size must be 0x64");

  void register_SPhysBodyTypeInfo();
} // namespace moho
