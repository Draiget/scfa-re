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
    SCFA_PACKED_PLACE(ECollisionShape mCollisionShape); // +0xA8
    SCFA_PACKED_PLACE(float mSizeX);                    // +0xAC
    SCFA_PACKED_PLACE(float mSizeY);                    // +0xB0
    SCFA_PACKED_PLACE(float mSizeZ);                    // +0xB4
    SCFA_PACKED_PLACE(float mAverageDensity);           // +0xB8
    SCFA_PACKED_PLACE(float mInertiaTensorX);           // +0xBC
    SCFA_PACKED_PLACE(SFootprint mFootprint);           // +0xD8
    fa::vector<fa::string> mCategories;       // +0x60
    fa::string mScriptModule;                 // +0x70
    fa::string mScriptClass;                  // +0x8C
    SCFA_RETAIL_PLACE(ECollisionShape mCollisionShape); // +0xA8
    SCFA_RETAIL_PLACE(float mSizeX);                    // +0xAC
    SCFA_RETAIL_PLACE(float mSizeY);                    // +0xB0
    SCFA_RETAIL_PLACE(float mSizeZ);                    // +0xB4
    SCFA_RETAIL_PLACE(float mAverageDensity);           // +0xB8
    SCFA_RETAIL_PLACE(float mInertiaTensorX);           // +0xBC
    float mInertiaTensorY;                    // +0xC0
    float mInertiaTensorZ;                    // +0xC4
    float mCollisionOffsetX;                  // +0xC8
    float mCollisionOffsetY;                  // +0xCC
    float mCollisionOffsetZ;                  // +0xD0
    std::int32_t mDesiredShooterCap;          // +0xD4
    SCFA_RETAIL_PLACE(SFootprint mFootprint); // +0xD8
    SFootprint mAltFootprint;                 // +0xE8
    std::uint8_t mLifeBarRender;              // +0xF8
    std::uint8_t mLifeBarPadding00F9_00FB[3]; // +0xF9
    float mLifeBarOffset;                     // +0xFC
    float mLifeBarSize;                       // +0x100
    float mLifeBarHeight;                     // +0x104
    float mSelectionSizeX;                    // +0x108
    float mSelectionSizeY;                    // +0x10C
    float mSelectionSizeZ;                    // +0x110
    float mSelectionCenterOffsetX;            // +0x114
    float mSelectionCenterOffsetY;            // +0x118
    float mSelectionCenterOffsetZ;            // +0x11C
    float mSelectionYOffset;                  // +0x120
    float mSelectionMeshScaleX;               // +0x124
    float mSelectionMeshScaleY;               // +0x128
    float mSelectionMeshScaleZ;               // +0x12C
    float mSelectionMeshUseTopAmount;         // +0x130
    float mSelectionThickness;                // +0x134
    float mUseOOBTestZoom;                    // +0x138
    fa::string mStrategicIconName;            // +0x13C
    /**
     * Strategic-icon draw-order tier. `CWldSession::RenderStrategicIcons` reads
     * it with a single-byte compare against `'A'` (0x41)
     * unit's icon has its own high-priority texture (>= 'A') or falls back
     * to the shared ground/air icon runs. Byte-sized, not the 32-bit word
     * this lane used to be typed as; the three bytes at +0x159..+0x15B are
     * unused padding up to `mStrategicIconRest`.
     */
    std::uint8_t mStrategicIconSortPriority;                // +0x158
    std::uint8_t mStrategicIconSortPriorityPad0159_015B[3]; // +0x159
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
    std::shared_ptr<CD3DBatchTexture> mStrategicIconRest;         // +0x15C
    std::shared_ptr<CD3DBatchTexture> mStrategicIconSelected;     // +0x164
    std::shared_ptr<CD3DBatchTexture> mStrategicIconOver;         // +0x16C
    std::shared_ptr<CD3DBatchTexture> mStrategicIconSelectedOver; // +0x174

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

  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mCategories) == 0x60,
    "REntityBlueprint::mCategories offset must be 0x60"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mScriptModule) == 0x70,
    "REntityBlueprint::mScriptModule offset must be 0x70"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mScriptClass) == 0x8C,
    "REntityBlueprint::mScriptClass offset must be 0x8C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mCollisionShape) == 0xA8,
    "REntityBlueprint::mCollisionShape offset must be 0xA8"
  );
  SCFA_LAYOUT_ASSERT(offsetof(REntityBlueprint, mSizeX) == 0xAC, "REntityBlueprint::mSizeX offset must be 0xAC");
  SCFA_LAYOUT_ASSERT(offsetof(REntityBlueprint, mSizeY) == 0xB0, "REntityBlueprint::mSizeY offset must be 0xB0");
  SCFA_LAYOUT_ASSERT(offsetof(REntityBlueprint, mSizeZ) == 0xB4, "REntityBlueprint::mSizeZ offset must be 0xB4");
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mCollisionOffsetX) == 0xC8,
    "REntityBlueprint::mCollisionOffsetX offset must be 0xC8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mDesiredShooterCap) == 0xD4,
    "REntityBlueprint::mDesiredShooterCap offset must be 0xD4"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mFootprint) == 0xD8,
    "REntityBlueprint::mFootprint offset must be 0xD8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mAltFootprint) == 0xE8,
    "REntityBlueprint::mAltFootprint offset must be 0xE8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mLifeBarRender) == 0xF8,
    "REntityBlueprint::mLifeBarRender offset must be 0xF8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mLifeBarOffset) == 0xFC,
    "REntityBlueprint::mLifeBarOffset offset must be 0xFC"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mLifeBarSize) == 0x100,
    "REntityBlueprint::mLifeBarSize offset must be 0x100"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mLifeBarHeight) == 0x104,
    "REntityBlueprint::mLifeBarHeight offset must be 0x104"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mSelectionSizeX) == 0x108,
    "REntityBlueprint::mSelectionSizeX offset must be 0x108"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mSelectionCenterOffsetX) == 0x114,
    "REntityBlueprint::mSelectionCenterOffsetX offset must be 0x114"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mSelectionYOffset) == 0x120,
    "REntityBlueprint::mSelectionYOffset offset must be 0x120"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mSelectionMeshScaleX) == 0x124,
    "REntityBlueprint::mSelectionMeshScaleX offset must be 0x124"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mSelectionMeshUseTopAmount) == 0x130,
    "REntityBlueprint::mSelectionMeshUseTopAmount offset must be 0x130"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mUseOOBTestZoom) == 0x138,
    "REntityBlueprint::mUseOOBTestZoom offset must be 0x138"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mStrategicIconName) == 0x13C,
    "REntityBlueprint::mStrategicIconName offset must be 0x13C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mStrategicIconSortPriority) == 0x158,
    "REntityBlueprint::mStrategicIconSortPriority offset must be 0x158"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mStrategicIconRest) == 0x15C,
    "REntityBlueprint::mStrategicIconRest offset must be 0x15C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mStrategicIconSelected) == 0x164,
    "REntityBlueprint::mStrategicIconSelected offset must be 0x164"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mStrategicIconOver) == 0x16C,
    "REntityBlueprint::mStrategicIconOver offset must be 0x16C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(REntityBlueprint, mStrategicIconSelectedOver) == 0x174,
    "REntityBlueprint::mStrategicIconSelectedOver offset must be 0x174"
  );
  SCFA_LAYOUT_ASSERT(sizeof(REntityBlueprint) == 0x17C, "REntityBlueprint size must be 0x17C");
} // namespace moho
