// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "moho/ai/CAiNavigatorImpl.h"
#include "moho/misc/WeakPtr.h"
#include "moho/sim/SOCellPos.h"

namespace scfa
{
  class ReadArchive;
  class RRef;
  class SerConstructResult;
} // namespace scfa

namespace moho
{
  class CAiNavigatorAir : public CAiNavigatorImpl
  {
  public:
    CAiNavigatorAir();

    explicit CAiNavigatorAir(Unit* unit);

    ~CAiNavigatorAir() override;

    /**
     * Builds a new `CAiNavigatorAir` for an archive load and hands it back unowned; its
     * members are loaded over it afterwards.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Loads base navigator state, destination weak link, current target, goal
     * position, and formation-tracking flag.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves base navigator state, destination weak link, current target, goal
     * position, and formation-tracking flag.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    void SetGoal(const SAiNavigatorGoal& goal) override;

    void SetDestUnit(Entity* destinationEntity) override;

    void AbortMove() override;

    void SetSpeedThroughGoal(bool enabled) override;

    [[nodiscard]]
    moho::math::Vector3f GetCurrentTargetPos() const override;

    [[nodiscard]]
    moho::math::Vector3f GetGoalPos() const override;

    [[nodiscard]]
    bool HasGoodPath() const override;

    [[nodiscard]]
    bool FollowingLeader() const override;

    void IgnoreFormation(bool ignore) override;

    [[nodiscard]]
    bool IsIgnoringFormation() const override;

    [[nodiscard]]
    bool AtGoal() const override;

    [[nodiscard]]
    bool CanPathTo(moho::math::Vector3f* outTargetPos, const SAiNavigatorGoal& goal) const override;

    int Execute() override;

  private:
    /**
     * Chooses the goal rectangle's perimeter cell nearest the unit (the
     * rectangle's only cell for a single-cell goal).
     */
    [[nodiscard]]
    SOCellPos BuildGoalCell(const SAiNavigatorGoal& goal) const;

    /**
     * Sends `mCurrentTargetPos` to unit motion with layer fallback logic.
     */
    void ApplyCurrentTargetToMotion();

    /**
     * Retargets motion at the destination entity, or aborts the move when that
     * entity is gone.
     */
    void UpdateCurrentTargetFromDestinationEntity();

    /**
     * Updates leader-follow target when formation-tracking is active.
     */
    void UpdateCurrentTargetFromFormation();

  public:
    static scfa::RType* sType;

    /**
     * What this navigator is chasing, if anything. Reflected as
     * `WeakPtr<Entity>` (`.?AV?$WeakPtr@VEntity@Moho@@@Moho@@`, 0x00F6B8A4)
     * by both serializers - an attack order on something seen only on radar
     * puts a `ReconBlip` in here, not a `Unit`.
     */
    WeakPtr<Entity> mDestinationEntity; // +0x68
    moho::math::Vector3f mCurrentTargetPos; // +0x70
    moho::math::Vector3f mGoalPos;          // +0x7C
    std::uint8_t mTrackFormationTarget; // +0x88
    std::uint8_t mPad89[3];             // +0x89
  };

  SCFA_LAYOUT_ASSERT(sizeof(CAiNavigatorAir) == 0x8C, "CAiNavigatorAir size must be 0x8C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiNavigatorAir, mDestinationEntity) == 0x68,
    "CAiNavigatorAir::mDestinationEntity offset must be 0x68"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiNavigatorAir, mCurrentTargetPos) == 0x70,
    "CAiNavigatorAir::mCurrentTargetPos offset must be 0x70"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CAiNavigatorAir, mGoalPos) == 0x7C, "CAiNavigatorAir::mGoalPos offset must be 0x7C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiNavigatorAir, mTrackFormationTarget) == 0x88,
    "CAiNavigatorAir::mTrackFormationTarget offset must be 0x88"
  );
} // namespace moho
