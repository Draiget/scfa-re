// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "moho/math/Quaternion.h"
#include "moho/math/Vector3.h"
#include "legacy/containers/String.h"
#include "moho/animation/IAniManipulator.h"
#include "moho/misc/WeakPtr.h"
#include "moho/lua/CScrLuaObjectFactory.h"

namespace scfa
{
  class ReadArchive;
  class RRef;
  class RType;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class Unit;

  /**
   * Tilts one watched bone so it points along the thrust its unit's motion is
   * producing, easing toward the new direction at a bounded turn rate, so a
   * hovering or flying unit's engine nozzles visibly swivel.
   *
   * The layout comes off the default constructor, which after chaining to
   * `IAniManipulator::IAniManipulator` writes both vftables, the two cap
   * vectors, and the two turn scalars. `sizeof` is pinned twice over: by
   * `CThrustManipulatorTypeInfo::Init`, and by `NewRef`, which passes 0xE8 to
   * `::operator new`.
   *
   * `mThrustBoneIndex`, `mRestDirection` and `mOrientation` are deliberately
   * absent from that list: neither constructor initializes them before the
   * watched bone is resolved, and the default constructor never does at all.
   *
   * This class previously existed only as reach-in views over an empty stub of
   * the same name -- `CThrustManipulatorSerializer` in this subsystem's .cpp
   * and a deleted overlay in `moho/sim/ManipulatorLuaFunctionThunks.cpp` --
   * with every use going through a `reinterpret_cast`. The stub inherited
   * `IAniManipulator::sType`; `sType` below is what separates them again.
   */
  class CThrustManipulator : public IAniManipulator
  {
  public:
    /**
     * Builds detached/default thrust-manipulator state for the reflection construction paths
     * (`CThrustManipulatorTypeInfo::NewRef`/`CtrRef`): no bound unit, empty label.
     */
    CThrustManipulator();

    /** Builds a thrust manipulator bound to `unit`'s actor and sim, watching `thrustBoneIndex`. */
    CThrustManipulator(const char* label, Unit* unit, int thrustBoneIndex);

    /**
     * Nothing of its own.
     */
    ~CThrustManipulator() override = default;

    /**
     * Turns the unit's motion force plus its roll-induced bone displacement into a thrust direction, clamps it per-axis
     * into the configured caps, and rotates the watched bone toward it by at most `mTurnSpeed` radians.
     */
    bool ManipulatorUpdate() override;

    /// Added in our engine implementation (sim_PoseSteadySkip): `mPoseWriteKind`
    /// codes of this type.
    static constexpr std::uint8_t kPoseWriteNone = 0u;
    static constexpr std::uint8_t kPoseWriteTurn = 1u;

    /**
     * Added in our engine implementation (sim_PoseSteadySkip): what this tick's update would write into the pose (a
     * code above, or `kPoseWriteUnknown`), and in `outSteady` whether it would leave this manipulator as it is.
     */
    [[nodiscard]] std::uint8_t EvaluatePoseStep(bool& outSteady) const;

  private:
    /// Engine refactor: the turn of `ManipulatorUpdate` without its stores, from the thrust bone's world
    /// position and the watched bone's composite orientation as the update reads them from the pose.
    [[nodiscard]] moho::math::Quaternionf NextThrustOrientation(
      const Unit& unit,
      const moho::math::Vector3f& boneWorldPos,
      const moho::math::Quaternionf& compositeOrient
    ) const;

  public:
    /**
     * Reads the `IAniManipulator` base payload, the owning unit's weak pointer, the label, the watched bone index and
     * thrusting flag, both cap vectors, both turn scalars, the rest direction and the orientation.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Writes the same eleven payloads `MemberDeserialize` reads, in the same
     * order.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Resolves and caches this class's reflected type descriptor. Unlike `CStorageManipulator`, which carries this body
     * twice -- every such use was inlined, the serializer helper's included.
     */
    [[nodiscard]] scfa::RType* GetClass() const override;

    /**
     * Pairs the complete object with its dynamic reflected type. The body dispatches `GetClass` through the subobject
     * vptr and then walks `this` back by the subobject offset.
     */
    scfa::RRef GetDerivedObjectRef() override;

    /// Cached reflected type descriptor, filled from `scfa::LookupRType` with
    /// the descriptor at 0x00F73B00.
    static scfa::RType* sType;

    /// The unit whose motion drives the thrust direction. Null on an instance
    /// built by the reflection construction paths, until deserialization
    /// binds one.
    SCFA_PACKED_PLACE(WeakPtr<Unit> mUnit);           // +0x80
    SCFA_PACKED_PLACE(std::int32_t mThrustBoneIndex); // +0xA4
    SCFA_PACKED_PLACE(bool mThrusting);               // +0xA8
    SCFA_PACKED_PLACE(std::uint8_t mPadA9_AB[3]{});   // +0xA9
    SCFA_PACKED_PLACE(moho::math::Vector3f mCapMin);  // +0xAC
    SCFA_PACKED_PLACE(moho::math::Vector3f mCapMax);  // +0xB8
    SCFA_PACKED_PLACE(float mTurnForceMult);          // +0xC4
    SCFA_PACKED_PLACE(float mTurnSpeed);              // +0xC8
    SCFA_PACKED_PLACE(moho::math::Vector3f mRestDirection);  // +0xCC
    SCFA_PACKED_PLACE(moho::math::Quaternionf mOrientation); // +0xD8
    SCFA_RETAIL_PLACE(WeakPtr<Unit> mUnit);           // +0x80
    /// Name this manipulator was created under. Written by both constructors
    /// and carried through save/load.
    fa::string mLabel; // +0x88
    /// Bone this manipulator swivels, and the bone whose world transform the
    /// roll correction is measured at.
    SCFA_RETAIL_PLACE(std::int32_t mThrustBoneIndex); // +0xA4
    /// Written `false` by both constructors and carried through save/load. Like
    /// `mLabel` -- no code path outside the two serializers touches +0xA8.
    SCFA_RETAIL_PLACE(bool mThrusting);             // +0xA8
    SCFA_RETAIL_PLACE(std::uint8_t mPadA9_AB[3]{}); // +0xA9
    /// Per-axis lower bound on the bone-local thrust direction.
    SCFA_RETAIL_PLACE(moho::math::Vector3f mCapMin); // +0xAC
    /// Per-axis upper bound on the bone-local thrust direction.
    SCFA_RETAIL_PLACE(moho::math::Vector3f mCapMax); // +0xB8
    /// Scales how much the roll-induced bone displacement adds to the thrust.
    SCFA_RETAIL_PLACE(float mTurnForceMult); // +0xC4
    /// Largest orientation change allowed per tick, in radians.
    SCFA_RETAIL_PLACE(float mTurnSpeed); // +0xC8
    /// The watched bone's local +Z axis at construction -- the direction the
    /// nozzle points before any thrust is applied, and the `currentUp` every
    /// shortest-arc delta is measured from.
    SCFA_RETAIL_PLACE(moho::math::Vector3f mRestDirection); // +0xCC
    /// The delta rotation applied to the watched bone last tick.
    SCFA_RETAIL_PLACE(moho::math::Quaternionf mOrientation); // +0xD8
#if SCFA_ARCH_64BIT
    /// Added in our engine implementation (sim_PoseSteadySkip), never saved: what the last update read from the
    /// pose -- the thrust bone's world position and the watched bone's composite orientation; `mSteadyValid`
    /// false when it returned before reading them.
    moho::math::Vector3f mSteadyBoneWorldPos{};
    moho::math::Quaternionf mSteadyCompositeOrient{};
    bool mSteadyValid = false;
#endif
  };

  SCFA_LAYOUT_ASSERT(offsetof(CThrustManipulator, mUnit) == 0x80, "CThrustManipulator::mUnit offset must be 0x80");
  SCFA_LAYOUT_ASSERT(offsetof(CThrustManipulator, mLabel) == 0x88, "CThrustManipulator::mLabel offset must be 0x88");
  SCFA_LAYOUT_ASSERT(
    offsetof(CThrustManipulator, mThrustBoneIndex) == 0xA4,
    "CThrustManipulator::mThrustBoneIndex offset must be 0xA4"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CThrustManipulator, mThrusting) == 0xA8,
    "CThrustManipulator::mThrusting offset must be 0xA8"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CThrustManipulator, mCapMin) == 0xAC, "CThrustManipulator::mCapMin offset must be 0xAC");
  SCFA_LAYOUT_ASSERT(offsetof(CThrustManipulator, mCapMax) == 0xB8, "CThrustManipulator::mCapMax offset must be 0xB8");
  SCFA_LAYOUT_ASSERT(
    offsetof(CThrustManipulator, mTurnForceMult) == 0xC4,
    "CThrustManipulator::mTurnForceMult offset must be 0xC4"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CThrustManipulator, mTurnSpeed) == 0xC8,
    "CThrustManipulator::mTurnSpeed offset must be 0xC8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CThrustManipulator, mRestDirection) == 0xCC,
    "CThrustManipulator::mRestDirection offset must be 0xCC"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CThrustManipulator, mOrientation) == 0xD8,
    "CThrustManipulator::mOrientation offset must be 0xD8"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CThrustManipulator) == 0xE8, "CThrustManipulator size must be 0xE8");
  /**
   * Metatable factory for `CThrustManipulator`. Declared beside the type so every
   * translation unit naming `CScrLuaMetatableFactory<CThrustManipulator>` uses this
   * specialization rather than instantiating the primary template.
   */
  template <>
  class CScrLuaMetatableFactory<CThrustManipulator> final : public CScrLuaObjectFactory
  {
  public:
    static CScrLuaMetatableFactory& Instance();

  protected:
    LuaPlus::LuaObject Create(LuaPlus::LuaState* state) override;

  private:
    CScrLuaMetatableFactory();
    static CScrLuaMetatableFactory sInstance;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(CScrLuaMetatableFactory<CThrustManipulator>) == 0x08,
    "CScrLuaMetatableFactory<CThrustManipulator> size must be 0x8"
  );

} // namespace moho
