// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
// Added in our engine implementation (see UiTransition.h).

#include "moho/ui/UiTransition.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

#include "lua/LuaObject.h"
#include "moho/misc/WeakPtr.h"
#include "moho/render/d3d/CD3DPrimBatcher.h"
#include "moho/render/font/MsdfTextGpuRenderer.h"
#include "moho/ui/UiRuntimeTypes.h"

namespace moho
{
  namespace
  {
    // Controls whose transition runs, or ended away from rest (a control left half faded): drawing asks them.
    std::vector<CMauiControl*> sAffected;

    bool AtRest(
      const UiTransitionState& s
    )
    {
      return s.mAlpha == 1.0f && s.mX == 0.0f && s.mY == 0.0f && s.mScale == 1.0f;
    }

    void Track(
      CMauiControl* const control
    )
    {
      if (std::find(sAffected.begin(), sAffected.end(), control) == sAffected.end()) {
        sAffected.push_back(control);
      }
    }

    float Lerp(
      const UiTransitionTrack& track,
      const float rest,
      const float e
    )
    {
      return track.mSet ? track.mFrom + (track.mTo - track.mFrom) * e : rest;
    }

    void Evaluate(
      UiTransitionState& s
    )
    {
      const UiTransitionSpec& spec = s.mRunning;
      const float run = s.mElapsed - spec.mDelay;
      const float t = run <= 0.0f ? 0.0f : (spec.mSeconds > 0.0f ? std::min(run / spec.mSeconds, 1.0f) : 1.0f);
      const float e = UiEaseValue(spec.mEase, t);
      s.mAlpha = std::clamp(Lerp(spec.mAlpha, 1.0f, e), 0.0f, 1.0f);
      s.mX = Lerp(spec.mX, 0.0f, e);
      s.mY = Lerp(spec.mY, 0.0f, e);
      s.mScale = std::max(Lerp(spec.mScale, 1.0f, e), 0.0f);
    }

    /** Marks `control` and the descendants not hidden on their own as drawn while their hide transition runs. */
    void SetLeaving(
      CMauiControl* const root,
      const bool leaving
    )
    {
      // marking happens before the hide reaches the subtree's flags, so a control hidden on its own stays out
      root->mLeaving = leaving && !root->mIsHidden;
      for (CMauiControl* c = root->DepthFirstSuccessor(root); c != nullptr; c = c->DepthFirstSuccessor(root)) {
        c->mLeaving = leaving && !c->mIsHidden;
      }
    }

    /** Resolves "from the current value" tracks of `spec` against where `s` is now. */
    UiTransitionSpec FromCurrent(
      const UiTransitionSpec& spec,
      const UiTransitionState& s
    )
    {
      UiTransitionSpec out = spec;
      const auto resolve = [](UiTransitionTrack& track, const float current) {
        if (track.mSet && std::isnan(track.mFrom)) {
          track.mFrom = current;
        }
      };
      resolve(out.mAlpha, s.mAlpha);
      resolve(out.mX, s.mX);
      resolve(out.mY, s.mY);
      resolve(out.mScale, s.mScale);
      return out;
    }
  } // namespace

  float UiEaseValue(
    const UiEase ease,
    const float t
  )
  {
    const float x = std::clamp(t, 0.0f, 1.0f);
    switch (ease) {
    case UiEase::Linear:
      return x;
    case UiEase::In:
      return x * x * x;
    case UiEase::Out: {
      const float u = 1.0f - x;
      return 1.0f - u * u * u;
    }
    case UiEase::InOut:
      return x < 0.5f ? 4.0f * x * x * x : 1.0f - std::pow(-2.0f * x + 2.0f, 3.0f) * 0.5f;
    case UiEase::Back: {
      constexpr float c1 = 1.70158f;
      constexpr float c3 = c1 + 1.0f;
      const float u = x - 1.0f;
      return 1.0f + c3 * u * u * u + c1 * u * u;
    }
    }
    return x;
  }

  void UI_StartTransition(
    CMauiControl* const control,
    const UiTransitionSpec& spec,
    const bool leaving
  )
  {
    if (control == nullptr) {
      return;
    }
    if (control->mTransitions == nullptr) {
      control->mTransitions = new UiTransitionState();
    }
    UiTransitionState& s = *control->mTransitions;
    if (s.mLeaving && !leaving) {
      SetLeaving(control, false); // shown again before the hide finished
    }
    s.mRunning = FromCurrent(spec, s);
    s.mActive = true;
    s.mLeaving = leaving;
    s.mElapsed = 0.0f;
    Evaluate(s);
    if (leaving) {
      SetLeaving(control, true);
    }
    Track(control);
  }

  void UI_OnHiddenChanged(
    CMauiControl* const control,
    const bool hidden
  )
  {
    UiTransitionState* const s = control != nullptr ? control->mTransitions : nullptr;
    if (s == nullptr) {
      return;
    }
    if (hidden && s->mHasHide) {
      UI_StartTransition(control, s->mHide, true);
    } else if (!hidden && s->mHasShow) {
      UI_StartTransition(control, s->mShow, false);
    } else if (!hidden && s->mLeaving) {
      // shown again while leaving, with no show transition: back at rest at once
      SetLeaving(control, false);
      s->mActive = false;
      s->mLeaving = false;
      s->mAlpha = 1.0f;
      s->mX = s->mY = 0.0f;
      s->mScale = 1.0f;
    }
  }

  void UI_AdvanceTransitions(
    const float deltaSeconds
  )
  {
    if (sAffected.empty()) {
      return;
    }
    std::vector<std::pair<WeakPtr<CScriptObject>, bool>> finished;
    for (std::size_t i = 0; i < sAffected.size();) {
      CMauiControl* const control = sAffected[i];
      UiTransitionState* const s = control->mTransitions;
      if (s == nullptr) {
        sAffected.erase(sAffected.begin() + static_cast<std::ptrdiff_t>(i));
        continue;
      }
      if (s->mActive) {
        s->mElapsed += std::max(deltaSeconds, 0.0f);
        Evaluate(*s);
        if (s->mElapsed >= s->mRunning.mDelay + s->mRunning.mSeconds) {
          s->mActive = false;
          const bool leaving = s->mLeaving;
          if (leaving) {
            // hidden now for good: drawn at rest the next time it is shown
            SetLeaving(control, false);
            s->mLeaving = false;
            s->mAlpha = 1.0f;
            s->mX = s->mY = 0.0f;
            s->mScale = 1.0f;
          }
          if (s->mRunning.mNotify) {
            finished.emplace_back(WeakPtr<CScriptObject>(static_cast<CScriptObject*>(control)), leaving);
          }
        }
      }
      if (!s->mActive && AtRest(*s)) {
        sAffected.erase(sAffected.begin() + static_cast<std::ptrdiff_t>(i));
        continue;
      }
      ++i;
    }
    // Lua last: a callback may start transitions, destroy controls or hide them.
    for (auto& [weak, leaving] : finished) {
      if (CScriptObject* const object = weak.GetObjectPtr(); object != nullptr) {
        static_cast<CMauiControl*>(object)->RunScriptWithBool("OnTransitionDone", leaving);
      }
    }
  }

  void UI_ForgetTransitions(
    CMauiControl* const control
  )
  {
    sAffected.erase(std::remove(sAffected.begin(), sAffected.end(), control), sAffected.end());
    delete control->mTransitions;
    control->mTransitions = nullptr;
  }

  bool UI_TransitionsRunning()
  {
    return !sAffected.empty();
  }

  UiDrawEffect UI_TransitionEffect(
    const CMauiControl* const control
  )
  {
    UiDrawEffect effect;
    for (const CMauiControl* c = control; c != nullptr; c = c->mParent) {
      const UiTransitionState* const s = c->mTransitions;
      if (s == nullptr || (!s->mActive && AtRest(*s))) {
        continue;
      }
      effect.mAlpha *= s->mAlpha;
      if (s->mScale != 1.0f || s->mX != 0.0f || s->mY != 0.0f) {
        // p -> (p - centre) * scale + centre + offset, after what the inner transitions did
        auto* const lv = const_cast<CMauiControl*>(c);
        const float cx =
          (CScriptLazyVar_float::GetValue(&lv->mLeftLV) + CScriptLazyVar_float::GetValue(&lv->mRightLV)) * 0.5f;
        const float cy =
          (CScriptLazyVar_float::GetValue(&lv->mTopLV) + CScriptLazyVar_float::GetValue(&lv->mBottomLV)) * 0.5f;
        effect.mX = (effect.mX - cx) * s->mScale + cx + s->mX;
        effect.mY = (effect.mY - cy) * s->mScale + cy + s->mY;
        effect.mScale *= s->mScale;
      }
    }
    return effect;
  }

  void UI_RenderWithEffect(
    CMauiControl* const control,
    CD3DPrimBatcher* const primBatcher,
    const int drawMask,
    const UiDrawEffect& effect
  )
  {
    if (primBatcher == nullptr || effect.mAlpha <= 0.0f || effect.mScale <= 0.0f) {
      return;
    }
    // What is queued was drawn without the effect: out it goes first, and what this control queues goes out
    // before the batcher is put back.
    MSDF_FlushPendingText();
    primBatcher->Flush();
    const VMatrix4 view = primBatcher->mViewMatrix;
    const float alpha = primBatcher->mAlphaMultiplier;
    VMatrix4 transform = VMatrix4::Identity();
    transform.r[0].x = effect.mScale;
    transform.r[1].y = effect.mScale;
    transform.r[3].x = effect.mX;
    transform.r[3].y = effect.mY;
    primBatcher->SetViewMatrix(VMatrix4::Multiply(transform, view));
    primBatcher->mAlphaMultiplier = alpha * effect.mAlpha;
    control->DoRender(primBatcher, drawMask);
    MSDF_FlushPendingText();
    primBatcher->Flush();
    primBatcher->mAlphaMultiplier = alpha;
    primBatcher->SetViewMatrix(view);
  }

  // --- Lua ----------------------------------------------------------------------------------------------------

  namespace
  {
    bool TrackField(
      lua_State* const L,
      const int table,
      const char* const key,
      UiTransitionTrack& track,
      std::string& why
    )
    {
      lua_pushstring(L, key);
      lua_rawget(L, table);
      bool ok = true;
      if (lua_isnumber(L, -1)) {
        track.mSet = true;
        track.mFrom = std::nanf(""); // from wherever it is when the transition starts
        track.mTo = static_cast<float>(lua_tonumber(L, -1));
        ok = std::isfinite(track.mTo);
      } else if (lua_istable(L, -1)) {
        const int pair = lua_gettop(L);
        lua_rawgeti(L, pair, 1);
        lua_rawgeti(L, pair, 2);
        if (lua_isnumber(L, -2) && lua_isnumber(L, -1)) {
          track.mSet = true;
          track.mFrom = static_cast<float>(lua_tonumber(L, -2));
          track.mTo = static_cast<float>(lua_tonumber(L, -1));
          ok = std::isfinite(track.mFrom) && std::isfinite(track.mTo);
        } else {
          why = std::string("'") + key + "' must be a number or { from, to }";
          ok = false;
        }
        lua_pop(L, 2);
      } else if (!lua_isnil(L, -1)) {
        why = std::string("'") + key + "' must be a number or { from, to }";
        ok = false;
      }
      lua_pop(L, 1);
      if (!ok && why.empty()) {
        why = std::string("'") + key + "' must be finite"; // a NaN target would never be reached
      }
      return ok;
    }
  } // namespace

  bool UiTransitionSpecFromLua(
    lua_State* const L,
    const int index,
    UiTransitionSpec& spec,
    std::string& why
  )
  {
    const int t = index < 0 ? lua_gettop(L) + index + 1 : index;
    if (!lua_istable(L, t)) {
      why = "a transition must be a table";
      return false;
    }
    spec = UiTransitionSpec{};
    if (
      !TrackField(L, t, "alpha", spec.mAlpha, why) || !TrackField(L, t, "x", spec.mX, why) ||
      !TrackField(L, t, "y", spec.mY, why) || !TrackField(L, t, "scale", spec.mScale, why)
    ) {
      return false;
    }
    // a NaN or infinite length would keep the transition (and a hidden control's drawing) running for good
    bool finite = true;
    const auto number = [&](const char* const key, float& out) {
      lua_pushstring(L, key);
      lua_rawget(L, t);
      if (lua_isnumber(L, -1)) {
        out = static_cast<float>(lua_tonumber(L, -1));
        finite = finite && std::isfinite(out);
      }
      lua_pop(L, 1);
    };
    number("seconds", spec.mSeconds);
    number("delay", spec.mDelay);
    if (!finite) {
      why = "'seconds' and 'delay' must be finite";
      return false;
    }
    spec.mSeconds = std::max(spec.mSeconds, 0.0f);
    spec.mDelay = std::max(spec.mDelay, 0.0f);

    lua_pushstring(L, "ease");
    lua_rawget(L, t);
    if (lua_isstring(L, -1)) {
      const char* const ease = lua_tostring(L, -1);
      static constexpr std::pair<const char*, UiEase> kEases[] = {
        {"linear", UiEase::Linear},
        {"in", UiEase::In},
        {"out", UiEase::Out},
        {"inout", UiEase::InOut},
        {"back", UiEase::Back}
      };
      bool known = false;
      for (const auto& [name, value] : kEases) {
        if (std::strcmp(name, ease) == 0) {
          spec.mEase = value;
          known = true;
        }
      }
      if (!known) {
        why = std::string("unknown ease '") + ease + "'";
        lua_pop(L, 1);
        return false;
      }
    }
    lua_pop(L, 1);

    lua_pushstring(L, "notify");
    lua_rawget(L, t);
    spec.mNotify = lua_toboolean(L, -1) != 0;
    lua_pop(L, 1);
    return true;
  }
} // namespace moho
