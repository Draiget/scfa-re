// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include <memory>
#include "legacy/containers/String.h"
#include "legacy/containers/Vector.h"
#include "moho/collision/ECollisionShape.h"
#include "moho/misc/InstanceCounter.h"
#include "moho/resource/blueprints/RBlueprint.h"
#include "moho/sim/SFootprint.h"

namespace scfa
{
  class RType;
}

namespace LuaPlus
{
  class LuaObject;
  class LuaState;
} // namespace LuaPlus

namespace moho
{
  class CD3DBatchTexture;
  struct RResId;
  class RRuleGameRules;
  struct RUnitBlueprint;

  /**
   * layout prefix for moho::REntityBlueprint.
   *
   * Verified from constructor/users:
   * - - see the field's own doc comment for the full resolution of a
   *   previously-flagged (and now closed) +0x60-vs-+0x64 discrepancy.
   */
  /**
   * The base holds +0x04..+0x5F: `mOwner`, `mBlueprintId`, `mDescription`
   * (+0x24, the optional label used by unique-name formatting), `mSource` and
   * `mBlueprintOrdinal` (+0x5C, the category bit index).
   */
  struct REntityBlueprint : public RBlueprint
  {
    // +0x00 is the vtable word. It is a real vptr rather than an opaque pointer
    // field.
    /**
     * `push 60h` / `push offset "Categories"` / `call
     * scfa::RType::AddField<fa::vector<fa::string>>` registers the
     * reflected "Categories" field at `this+0x60` with an explicit
     * `vector<string>` type descriptor; the very next reflected field
     * (`push 70h` / "ScriptModule" / `AddField<fa::string>`) starts
     * exactly 0x10 bytes later, so the reflected field spans the full
     * `[0x60, 0x70)` range with no gap.
     *
     * The ctor's zero-triple at `+0x64`/`+0x68`/`+0x6C` is exactly
     * `first_`/`last_`/ `end_`; `+0x60` (`myProxy_`) is left uninitialized by
     * the ctor for the same reason the following string's allocator-cookie word
     * (`mScriptModule`'s `alVal` at `+0x70`) is also left unzeroed - neither is
     * read anywhere in this binary. All four sources therefore agree on one
     * layout; none actually conflicts.
     */
    SCFA_PACKED_PLACE(ECollisionShape mCollisionShape);
    SCFA_PACKED_PLACE(float mSizeX);
    SCFA_PACKED_PLACE(float mSizeY);
    SCFA_PACKED_PLACE(float mSizeZ);
    SCFA_PACKED_PLACE(float mAverageDensity);
    SCFA_PACKED_PLACE(float mInertiaTensorX);
    SCFA_PACKED_PLACE(SFootprint mFootprint);
    fa::vector<fa::string> mCategories;
    fa::string mScriptModule;
    fa::string mScriptClass;
    SCFA_RETAIL_PLACE(ECollisionShape mCollisionShape);
    SCFA_RETAIL_PLACE(float mSizeX);
    SCFA_RETAIL_PLACE(float mSizeY);
    SCFA_RETAIL_PLACE(float mSizeZ);
    SCFA_RETAIL_PLACE(float mAverageDensity);
    SCFA_RETAIL_PLACE(float mInertiaTensorX);
    float mInertiaTensorY;
    float mInertiaTensorZ;
    float mCollisionOffsetX;
    float mCollisionOffsetY;
    float mCollisionOffsetZ;
    std::int32_t mDesiredShooterCap;
    SCFA_RETAIL_PLACE(SFootprint mFootprint);
    SFootprint mAltFootprint;
    std::uint8_t mLifeBarRender;
    std::uint8_t mLifeBarPadding00F9_00FB[3];
    float mLifeBarOffset;
    float mLifeBarSize;
    float mLifeBarHeight;
    float mSelectionSizeX;
    float mSelectionSizeY;
    float mSelectionSizeZ;
    float mSelectionCenterOffsetX;
    float mSelectionCenterOffsetY;
    float mSelectionCenterOffsetZ;
    float mSelectionYOffset;
    float mSelectionMeshScaleX;
    float mSelectionMeshScaleY;
    float mSelectionMeshScaleZ;
    float mSelectionMeshUseTopAmount;
    float mSelectionThickness;
    float mUseOOBTestZoom;
    fa::string mStrategicIconName;
    /**
     * Strategic-icon draw-order tier. `CWldSession::RenderStrategicIcons` reads
     * it with a single-byte compare against `'A'` (0x41)
     * unit's icon has its own high-priority texture (>= 'A') or falls back
     * to the shared ground/air icon runs. Byte-sized, not the 32-bit word
     * this lane used to be typed as; the three bytes at +0x159..+0x15B are
     * unused padding up to `mStrategicIconRest`.
     */
    std::uint8_t mStrategicIconSortPriority;
    std::uint8_t mStrategicIconSortPriorityPad0159_015B[3];
    /**
     * Four cached strategic-icon textures for this blueprint - rest, selected,
     * mouse-over and selected+mouse-over - read by the icon-texture picker
     * inlined into `CWldSession::RenderStrategicIcons`'s callee chain. Retyped
     * from `boost::weak_ptr` to `boost::shared_ptr` (same 8-byte `{px, pn}`
     * layout, so the offsets below are unaffected): the reader promotes each
     * one with a bare `lock xadd [pn+4], 1` and no zero-check beforehand. A
     * real `weak_ptr::lock()` goes through `shared_count(weak_count const&)`'s
     * `add_ref_lock()`, which *does* check for an expired control block first
     * (`dependencies/boost_1_34_1/boost/detail/shared_count.hpp`), so this is
     * an ordinary `shared_ptr` copy-construct (unconditional increment when the
     * control block pointer is non-null), not a weak-to-shared promotion.
     */
    std::shared_ptr<CD3DBatchTexture> mStrategicIconRest;
    std::shared_ptr<CD3DBatchTexture> mStrategicIconSelected;
    std::shared_ptr<CD3DBatchTexture> mStrategicIconOver;
    std::shared_ptr<CD3DBatchTexture> mStrategicIconSelectedOver;

    static scfa::RType* sType;

    /**
     * Local source compatibility constructor for scratch/entity-copy lanes
     * that need default-initialized storage.
     */
    REntityBlueprint();

    /**
     * Runs base blueprint construction and seeds entity-blueprint physical,
     * footprint, life-bar, selection, and strategic-icon defaults.
     */
    REntityBlueprint(RRuleGameRules* owner, const RResId& resId);

    /**
     * Releases strategic-icon weak-pointer lanes, destroys derived entity
     * string/vector fields, then tears down base blueprint ownership lanes.
     */
    ~REntityBlueprint() override;

    /**
     * Initializes default footprint extents and inertia tensor values for entity blueprints before derived blueprint
     * init code runs. Overrides `RBlueprint::OnInitBlueprint` (slot 3).
     */
    void OnInitBlueprint() override;

    /**
     * Base entity-blueprint mobility query. Returns false for the base type.
     */
    [[nodiscard]] virtual bool IsMobile() const;

    /**
     * Base entity-blueprint unit cast hook. Returns nullptr for the base type.
     */
    [[nodiscard]] virtual const RUnitBlueprint* IsUnitBlueprint() const;
  };
} // namespace moho
