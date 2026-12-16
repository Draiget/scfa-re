// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "moho/ai/CAiNavigatorImpl.h"
#include "moho/ai/CAiPathNavigator.h"
#include "moho/misc/WeakPtr.h"

namespace scfa
{
  class ReadArchive;
  class RRef;
  class SerConstructResult;
} // namespace scfa

namespace moho
{
  class CAiNavigatorLand : public CAiNavigatorImpl
  {
  public:
    CAiNavigatorLand();

    explicit CAiNavigatorLand(Unit* unit);

    ~CAiNavigatorLand() override;

    /**
     * Builds a new `CAiNavigatorLand` for an archive load and hands it back unowned; its
     * members are loaded over it afterwards.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Loads base navigator state, owned path-navigator pointer, destination-unit
     * weak link, and goal rectangle payload.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves base navigator state, owned path-navigator pointer,
     * destination-unit weak link, and goal rectangle payload.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    void SetGoal(const SAiNavigatorGoal& goal) override;

    void SetDestUnit(Entity* destinationEntity) override;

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

    void Func1() override;

    [[nodiscard]]
    SNavPath* GetNavPath() const override;

    [[nodiscard]]
    bool NavigatorMakeIdle() override;

    int Execute() override;

  private:
    void ApplyGoalAndStartPathing(const SAiNavigatorGoal& goal);

  public:
    static scfa::RType* sType;

    CAiPathNavigator* mPathNavigator; // +0x68
    /**
     * What this navigator is chasing, if anything. Reflected as
     * `WeakPtr<Entity>` (`.?AV?$WeakPtr@VEntity@Moho@@@Moho@@`, 0x00F6B8A4) - a
     * target seen only on radar is a `ReconBlip` rather than a `Unit`.
     */
    WeakPtr<Entity> mDestinationEntity; // +0x6C
    SAiNavigatorGoal mGoal;             // +0x74
  };

  SCFA_LAYOUT_ASSERT(sizeof(CAiNavigatorLand) == 0x98, "CAiNavigatorLand size must be 0x98");
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiNavigatorLand, mPathNavigator) == 0x68,
    "CAiNavigatorLand::mPathNavigator offset must be 0x68"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiNavigatorLand, mDestinationEntity) == 0x6C,
    "CAiNavigatorLand::mDestinationEntity offset must be 0x6C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CAiNavigatorLand, mGoal) == 0x74, "CAiNavigatorLand::mGoal offset must be 0x74");
} // namespace moho
