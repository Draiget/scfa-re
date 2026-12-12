// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. No license is granted; see LEGAL.md.
#include "remote/client/OwnUnitPredictor.h"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace scfa::remote::client
{
  namespace
  {
    constexpr float kPi = std::numbers::pi_v<float>;
    /** Beats a goal in the data may still steer a unit that hasn't got going yet (path search, turning on the spot). */
    constexpr std::int32_t kStartGraceBeats = 10;
    /** A goal is dropped this long after it went in, or once the unit stands this close to it. */
    constexpr std::int32_t kGoalLifeBeats = 300;
    constexpr float kArrived = 1.0f;
    /** Most beats the prediction carries a unit on past the newest view. */
    constexpr std::int32_t kMostPredictedBeats = 32;
    /** World units between members of a group moved together, for the radius its shape is pulled into. */
    constexpr float kGroupSpacing = 2.5f;

    struct SQuat
    {
      float w = 1.0f;
      float x = 0.0f;
      float y = 0.0f;
      float z = 0.0f;
    };

    [[nodiscard]] SQuat QuatOf(
      const SSynthTransform& t
    ) noexcept
    {
      return {t.qw, t.qx, t.qy, t.qz};
    }

    void SetQuat(
      SSynthTransform& t,
      const SQuat& q
    ) noexcept
    {
      t.qw = q.w;
      t.qx = q.x;
      t.qy = q.y;
      t.qz = q.z;
    }

    [[nodiscard]] SQuat Multiply(
      const SQuat& a,
      const SQuat& b
    ) noexcept
    {
      return {
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
        a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
      };
    }

    [[nodiscard]] SQuat Conjugate(
      const SQuat& q
    ) noexcept
    {
      return {q.w, -q.x, -q.y, -q.z};
    }

    [[nodiscard]] SQuat Normalized(
      const SQuat& q
    ) noexcept
    {
      const float length = std::sqrt(q.w * q.w + q.x * q.x + q.y * q.y + q.z * q.z);
      if (!(length > 1e-6f)) {
        return {};
      }
      return {q.w / length, q.x / length, q.y / length, q.z / length};
    }

    /** `q` scaled towards no rotation: `fraction` 1 keeps it, 0 is none (normalised linear blend, short way). */
    [[nodiscard]] SQuat Fade(
      const SQuat& q,
      const float fraction
    ) noexcept
    {
      const float sign = q.w < 0.0f ? -1.0f : 1.0f;
      return Normalized(
        {1.0f - fraction + fraction * q.w * sign, fraction * q.x * sign, fraction * q.y * sign, fraction * q.z * sign}
      );
    }

    /** A turn of `radians` about the world's up axis. */
    [[nodiscard]] SQuat AboutUp(
      const float radians
    ) noexcept
    {
      return {std::cos(radians * 0.5f), 0.0f, std::sin(radians * 0.5f), 0.0f};
    }

    /** The heading of the transform's forward (+z) axis on the ground, radians from +z towards +x. */
    [[nodiscard]] float YawOf(
      const SQuat& q
    ) noexcept
    {
      // The rotated (0, 0, 1): its x and z.
      const float fx = 2.0f * (q.x * q.z + q.w * q.y);
      const float fz = 1.0f - 2.0f * (q.x * q.x + q.y * q.y);
      return std::atan2(fx, fz);
    }

    [[nodiscard]] float WrapAngle(
      float radians
    ) noexcept
    {
      while (radians > kPi) {
        radians -= 2.0f * kPi;
      }
      while (radians < -kPi) {
        radians += 2.0f * kPi;
      }
      return radians;
    }

    [[nodiscard]] float Distance(
      const SSynthTransform& a,
      const SSynthTransform& b
    ) noexcept
    {
      const float dx = a.px - b.px;
      const float dy = a.py - b.py;
      const float dz = a.pz - b.pz;
      return std::sqrt(dx * dx + dy * dy + dz * dz);
    }

    /**
     * The length of (x, z). Not std::hypot: glibc 2.35 gave hypotf a new symbol version, which the Linux client may
     * not need (tools/release/linux/elf_glibc_versions.py --max 2.34); the square root is one instruction.
     */
    [[nodiscard]] float PlaneLength(
      const float x,
      const float z
    ) noexcept
    {
      return std::sqrt(x * x + z * z);
    }

    [[nodiscard]] float GroundDistance(
      const float ax,
      const float az,
      const float bx,
      const float bz
    ) noexcept
    {
      return PlaneLength(ax - bx, az - bz);
    }
  } // namespace

  void COwnUnitPredictor::OnServerTransform(
    const std::int32_t beat,
    const std::uint32_t id,
    const SSynthTransform& at,
    const SPredictMotion& motion
  )
  {
    SUnit& unit = mUnits[id];
    unit.motion = motion;
    if (!unit.history.empty() && unit.history.back().beat >= beat) {
      // The same beat again (a catch-up of one already held): the newer data wins.
      while (!unit.history.empty() && unit.history.back().beat >= beat) {
        unit.history.pop_back();
      }
    }
    unit.history.push_back({beat, at});
  }

  void COwnUnitPredictor::EndServerBeat(
    const std::int32_t beat
  )
  {
    mNewest = std::max(mNewest, beat);
    for (auto& [id, unit] : mUnits) {
      (void)id;
      // Goals the data holds: only the newest of them stays (the destination the prediction stops at).
      std::int32_t newestHeld = -1;
      std::uint64_t newestHeldCommand = 0;
      for (const SGoal& goal : unit.goals) {
        if (goal.answered && goal.beat <= mNewest && goal.command >= newestHeldCommand) {
          newestHeldCommand = goal.command;
          newestHeld = goal.beat;
        }
      }
      SSynthTransform now;
      const bool known = AuthAt(unit, mNewest, now);
      std::erase_if(unit.goals, [&](const SGoal& goal) {
        if (!goal.answered || goal.beat > mNewest) {
          return false;
        }
        if (goal.command < newestHeldCommand) {
          return true;
        }
        if (mNewest - goal.beat > kGoalLifeBeats) {
          return true;
        }
        return known && newestHeld >= 0 && GroundDistance(now.px, now.pz, goal.x, goal.z) < kArrived;
      });
      Trim(unit);
    }
  }

  void COwnUnitPredictor::Forget(
    const std::uint32_t id
  )
  {
    mUnits.erase(id);
  }

  void COwnUnitPredictor::OnCommandSent(
    SSentCommand command
  )
  {
    ++mStats.commands;
    const std::uint64_t sequence = ++mSent;
    if (command.move && mConfig.enabled) {
      ++mStats.moveCommands;
      // A group keeps its shape around the click (the sim forms it up there): each unit's goal is the target plus its
      // offset from the group's middle, pulled in to a radius that grows with the group.
      std::vector<std::pair<SUnit*, SSynthTransform>> group;
      float cx = 0.0f;
      float cz = 0.0f;
      for (const std::uint32_t id : command.ids) {
        const auto found = mUnits.find(id);
        SSynthTransform at;
        if (found == mUnits.end() || !found->second.motion.leads || !AuthAt(found->second, mNewest, at)) {
          continue;
        }
        group.emplace_back(&found->second, at);
        cx += at.px;
        cz += at.pz;
      }
      if (!group.empty()) {
        cx /= static_cast<float>(group.size());
        cz /= static_cast<float>(group.size());
      }
      const float radius = kGroupSpacing * std::sqrt(static_cast<float>(group.size()));
      for (auto& [unit, at] : group) {
        float ox = group.size() > 1u ? at.px - cx : 0.0f;
        float oz = group.size() > 1u ? at.pz - cz : 0.0f;
        const float length = PlaneLength(ox, oz);
        if (length > radius && length > 1e-6f) {
          ox *= radius / length;
          oz *= radius / length;
        }
        SGoal goal;
        goal.command = sequence;
        goal.x = command.x + ox;
        goal.y = command.y;
        goal.z = command.z + oz;
        goal.beat = command.expectedBeat;
        unit->goals.push_back(goal);
      }
    }
    mPending.push_back({sequence, command.move, std::move(command.ids)});
  }

  void COwnUnitPredictor::OnCommandAnswered(
    const std::optional<std::int32_t> beat
  )
  {
    ++mStats.answered;
    if (mPending.empty()) {
      ++mStats.answerOrderLost;
      return;
    }
    const SPending pending = std::move(mPending.front());
    mPending.pop_front();
    if (!beat) {
      ++mStats.refused;
    }
    if (!pending.move) {
      return;
    }
    for (const std::uint32_t id : pending.ids) {
      const auto found = mUnits.find(id);
      if (found == mUnits.end()) {
        continue;
      }
      std::vector<SGoal>& goals = found->second.goals;
      if (!beat) {
        std::erase_if(goals, [&](const SGoal& goal) {
          return goal.command == pending.sequence;
        });
        continue;
      }
      for (SGoal& goal : goals) {
        if (goal.command == pending.sequence) {
          goal.beat = *beat;
          goal.answered = true;
        }
      }
    }
  }

  void COwnUnitPredictor::BeginDisplay(
    const std::int32_t displayBeat,
    const std::int32_t leadBeats,
    const bool advanced
  )
  {
    const std::int32_t lead = mConfig.enabled ? std::clamp(leadBeats, 0, std::max(0, mConfig.maxLeadBeats)) : 0;
    mDisplayBeat = displayBeat + lead;
    mLowestDisplay = displayBeat;
    mAdvanced = advanced;
  }

  bool COwnUnitPredictor::Display(
    const std::uint32_t id,
    SSynthTransform& last,
    SSynthTransform& cur
  )
  {
    const auto found = mUnits.find(id);
    if (found == mUnits.end()) {
      return false;
    }
    SUnit& unit = found->second;
    if (!unit.motion.leads || !mConfig.enabled) {
      unit.shown = false; // shown with everything else from here on
      return false;
    }
    if (!mAdvanced) {
      // A beat with no display time: hold what the screen shows.
      if (!unit.shown) {
        return false;
      }
      last = unit.shownAt;
      cur = unit.shownAt;
      return true;
    }
    const std::int32_t beat = mDisplayBeat;
    SSynthTransform raw;
    if (!Raw(unit, beat, raw)) {
      return false;
    }
    if (unit.shown) {
      // What the client learned since the last tick, as a correction of that tick's place.
      SSynthTransform again;
      if (Raw(unit, unit.rawBeat, again)) {
        const float dx = unit.rawAt.px - again.px;
        const float dy = unit.rawAt.py - again.py;
        const float dz = unit.rawAt.pz - again.pz;
        const float length = std::sqrt(dx * dx + dy * dy + dz * dz);
        if (length > 1e-4f) {
          ++mStats.corrections;
          mStats.correctionSum += length;
          mStats.correctionMost = std::max(mStats.correctionMost, static_cast<double>(length));
        }
        unit.ex += dx;
        unit.ey += dy;
        unit.ez += dz;
        SetQuat(unit.eq, Normalized(Multiply(Multiply(QuatOf(unit.rawAt), Conjugate(QuatOf(again))), QuatOf(unit.eq))));
      }
      // A tick that doesn't follow on from the last (the lead changed): the screen keeps going from where it was.
      if (beat != unit.rawBeat + 1) {
        SSynthTransform next;
        if (Raw(unit, unit.rawBeat + 1, next)) {
          unit.ex += next.px - raw.px;
          unit.ey += next.py - raw.py;
          unit.ez += next.pz - raw.pz;
          SetQuat(unit.eq, Normalized(Multiply(Multiply(QuatOf(next), Conjugate(QuatOf(raw))), QuatOf(unit.eq))));
        }
      }
      const float error = std::sqrt(unit.ex * unit.ex + unit.ey * unit.ey + unit.ez * unit.ez);
      if (error > mConfig.snapDistance) {
        ++mStats.snaps;
        unit.ex = unit.ey = unit.ez = 0.0f;
        unit.eq = SSynthTransform{};
      } else {
        const float keep = mConfig.smoothSeconds > 0.0f ? std::exp(-mConfig.beatSeconds / mConfig.smoothSeconds) : 0.0f;
        unit.ex *= keep;
        unit.ey *= keep;
        unit.ez *= keep;
        SetQuat(unit.eq, Fade(QuatOf(unit.eq), keep));
      }
    }
    SSynthTransform shown = raw;
    shown.px += unit.ex;
    shown.py += unit.ey;
    shown.pz += unit.ez;
    SetQuat(shown, Normalized(Multiply(QuatOf(unit.eq), QuatOf(raw))));

    last = unit.shown ? unit.shownAt : shown;
    cur = shown;
    unit.shown = true;
    unit.shownAt = shown;
    unit.rawAt = raw;
    unit.rawBeat = beat;
    ++mStats.displayed;
    mStats.ledDisplayed += beat > mLowestDisplay ? 1u : 0u;
    mStats.predictedDisplayed += beat > mNewest ? 1u : 0u;
    return true;
  }

  void COwnUnitPredictor::ForEachUnit(
    const std::function<void(std::uint32_t)>& visit
  ) const
  {
    for (const auto& [id, unit] : mUnits) {
      (void)unit;
      visit(id);
    }
  }

  bool COwnUnitPredictor::RawAt(
    const std::uint32_t id,
    const std::int32_t beat,
    SSynthTransform& out
  ) const
  {
    const auto found = mUnits.find(id);
    return found != mUnits.end() && Raw(found->second, beat, out);
  }

  bool COwnUnitPredictor::AuthAt(
    const SUnit& unit,
    const std::int32_t beat,
    SSynthTransform& out
  )
  {
    const SSample* best = nullptr;
    for (auto it = unit.history.rbegin(); it != unit.history.rend(); ++it) {
      if (it->beat <= beat) {
        best = &*it;
        break;
      }
    }
    if (best == nullptr) {
      // Older than anything held: the oldest is the best guess (a unit first seen after that beat).
      if (unit.history.empty()) {
        return false;
      }
      best = &unit.history.front();
    }
    out = best->at;
    return true;
  }

  const COwnUnitPredictor::SGoal* COwnUnitPredictor::GoalAt(
    const SUnit& unit,
    const std::int32_t beat
  ) const
  {
    const SGoal* best = nullptr;
    for (const SGoal& goal : unit.goals) {
      // A goal the server hasn't answered isn't in the data at any beat the client holds.
      const std::int32_t from = goal.answered ? goal.beat : std::max(goal.beat, mNewest + 1);
      if (from <= beat && (best == nullptr || goal.command > best->command)) {
        best = &goal;
      }
    }
    return best;
  }

  bool COwnUnitPredictor::Raw(
    const SUnit& unit,
    const std::int32_t beat,
    SSynthTransform& out
  ) const
  {
    if (beat <= mNewest || mNewest < 0) {
      return AuthAt(unit, beat, out);
    }
    SSynthTransform now;
    if (!AuthAt(unit, mNewest, now)) {
      return false;
    }
    SSynthTransform before = now;
    (void)AuthAt(unit, mNewest - 1, before);
    if (Distance(before, now) > kMaxSynthStep) {
      before = now; // a teleport: no motion to carry on
    }

    const float dt = mConfig.beatSeconds;
    const SPredictMotion& motion = unit.motion;
    // A blueprint without MaxBrake brakes at MaxAcceleration, as the engine's steering does (SteeringParams,
    // 0x006990E0: MaxBrake at 0x0069923D is used only when not 0, else the acceleration stays, 0x00699256). Without
    // this the commanders, which have none, stopped dead in the prediction when sent the other way.
    const float brake = motion.brake > 0.0f ? motion.brake : motion.acceleration;
    float x = now.px;
    float y = now.py;
    float z = now.pz;
    const float vx = now.px - before.px; // per beat
    const float vy = now.py - before.py;
    const float vz = now.pz - before.pz;
    float speed = PlaneLength(vx, vz) / dt; // per second
    const float dataSpeed = speed;         // the newest view's: whether the unit got going on an order it holds
    const float baseYaw = YawOf(QuatOf(now));
    const float turnPerBeat = WrapAngle(baseYaw - YawOf(QuatOf(before)));
    float heading = speed > 0.05f ? std::atan2(vx, vz) : baseYaw;
    float facing = baseYaw; // where the model points (moving backwards it differs from the heading)

    // The destination the data's last order goes to: carrying on stops there.
    const SGoal* destination = nullptr;
    for (const SGoal& goal : unit.goals) {
      if (goal.answered && goal.beat <= mNewest && (destination == nullptr || goal.command > destination->command)) {
        destination = &goal;
      }
    }

    const std::int32_t steps = std::min(beat - mNewest, kMostPredictedBeats);
    for (std::int32_t step = 1; step <= steps; ++step) {
      const std::int32_t at = mNewest + step;
      const SGoal* goal = GoalAt(unit, at);
      bool steer = false;
      if (goal != nullptr && motion.maxSpeed > 0.0f) {
        const bool inData = goal->answered && goal->beat <= mNewest;
        const float distance = GroundDistance(x, z, goal->x, goal->z);
        // An order the data doesn't hold yet, or one it holds that the unit hasn't got going on.
        steer = !inData ||
          (mNewest - goal->beat < kStartGraceBeats && dataSpeed < 0.3f * motion.maxSpeed && distance > kArrived);
      }
      if (steer) {
        const float dx = goal->x - x;
        const float dz = goal->z - z;
        const float distance = PlaneLength(dx, dz);
        if (distance > 0.05f) {
          const float wanted = std::atan2(dx, dz);
          const float turn = WrapAngle(wanted - facing);
          const float most =
            motion.turnRateDegrees > 0.0f ? motion.turnRateDegrees * (kPi / 180.0f) * dt : std::abs(turn);
          facing = WrapAngle(facing + std::clamp(turn, -most, most));
          heading = facing;
          // Slow enough to stop at the target; barely moving while facing away from it.
          float target = motion.maxSpeed;
          if (brake > 0.0f) {
            target = std::min(target, std::sqrt(2.0f * brake * distance));
          }
          const float off = std::abs(WrapAngle(wanted - facing));
          if (off > kPi * 0.5f) {
            target = std::min(target, motion.maxSpeed * 0.1f);
          }
          const float up = motion.acceleration > 0.0f ? motion.acceleration * dt : target;
          const float down = brake > 0.0f ? brake * dt : speed;
          speed = std::clamp(target, speed - down, speed + up);
          speed = std::max(speed, 0.0f);
          const float move = std::min(speed * dt, distance);
          x += std::sin(heading) * move;
          z += std::cos(heading) * move;
        } else {
          speed = 0.0f;
        }
      } else {
        // Carried on by the last beat's motion, stopping at the data's destination.
        float sx = vx;
        float sz = vz;
        if (destination != nullptr) {
          const float distance = GroundDistance(x, z, destination->x, destination->z);
          const float stepLength = PlaneLength(sx, sz);
          if (stepLength > distance && stepLength > 1e-6f) {
            sx *= distance / stepLength;
            sz *= distance / stepLength;
          }
          if (distance < 0.05f) {
            sx = 0.0f;
            sz = 0.0f;
          }
        }
        x += sx;
        z += sz;
        y += motion.groundFollow ? 0.0f : vy;
        facing = WrapAngle(facing + turnPerBeat);
      }
    }

    out = now;
    out.px = x;
    out.pz = z;
    out.py = motion.groundFollow && mHeights ? mHeights(x, z) : y;
    SetQuat(out, Normalized(Multiply(AboutUp(WrapAngle(facing - baseYaw)), QuatOf(now))));
    return true;
  }

  void COwnUnitPredictor::Trim(
    SUnit& unit
  ) const
  {
    // Keep what the display may still ask for: from just before the lowest display beat on, and at least two.
    const std::int32_t keepFrom = std::min(mLowestDisplay, mNewest) - 2;
    while (unit.history.size() > 2u && unit.history[1].beat <= keepFrom) {
      unit.history.pop_front();
    }
  }
} // namespace scfa::remote::client
