// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/misc/WeakSet.h"
#include <cstddef>
#include <cstdint>

#include <memory>
#include <vector>

#include "scfa/core/utils/SharedPtrUtils.h"
#include "moho/math/Vector3f.h"
#include "moho/misc/WeakPtr.h"
#include "moho/ui/UiRuntimeTypes.h"

namespace moho
{
  class CameraImpl;
  class CD3DPrimBatcher;
  class CGeomSolid3;
  class CWldSession;
  class CWldTerrainDecal;
  class IDecalManager;
  class RD3DTextureResource;

  // Global selection-bracket weak-set, defined in moho/ui/UiRuntimeTypes.cpp.
  // SelectionDragger2D::~SelectionDragger2D() clears it as part of its
  // derived-destructor body.
  extern WeakSet<UserEntity> sSelectionBrackets;

  /**
   * Added in our engine implementation (`ui_TransportPreOrders`): the entity ids, ascending, of carried units whose
   * drop hologram (`UserUnit::GetAllSelectionBracketPositionOverrides`) lies in `solid`.
   */
  [[nodiscard]] std::vector<std::uint32_t> CargoHologramsInSolid(const CGeomSolid3& solid);

  /**
   * Interface layer between `IMauiDragger` and the concrete selection
   * draggers: a dragger the world view is allowed to draw.
   *
   * RTTI proves the layer exists and where it sits.
   *
   * The class is abstract, 0                 ; base weak head cleared mov
   * [eax], drains the weak chain.
   */
  class ISelectionDragger : public IMauiDragger
  {
  public:
    /**
     * Draws the dragger's on-screen feedback through the shared prim batcher. `SelectionDragger2D` draws the selection
     * rectangle; `SelectionDragger3D`'s override is an empty `retn 4`. Dispatched inside `moho::CUIWorldView::Draw`
     */
    virtual void Render(CD3DPrimBatcher* batcher) = 0;
  };

  SCFA_LAYOUT_ASSERT(sizeof(ISelectionDragger) == 0x08, "ISelectionDragger size must be 0x08");

  /**
   * Base runtime state shared by 2D/3D selection draggers.
   *
   * The instruction right before it, is the inlined base constructor clearing
   * the `IMauiDragger`/`WeakObject` head - which is what proves the dragger
   * bases sit at offset 0 and that +0x04 is theirs, not this class's.
   *
   * Slot +0x08 (`SelectionDragger::DragRelease`, 485 instructions) is a genuine
   * override, in SelectionDragger.cpp. Its no-modifier branch drives a
   * per-priority `WeakSet<UserEntity>` bucket vector; the three
   * CWldSession.cpp-local helpers this slot used to depend on are all
   * file-private (anonymous namespace) to that TU, so the body does not call
   * them directly - it reaches the identical observable behavior through the
   * already-public `WeakSet<UserEntity>` API instead (`Find`, `find`, `Add`,
   * `Iterator_inc`, `IsEmptyAfterPrune`, `ReleaseStorage`) plus this file's own
   * `AddSelectionRange`/`DecodeSelectionEntity` helpers. The bucket-vector
   * growth path (a hand-rolled `vector<WeakSet<UserEntity>>::resize`) is
   * likewise not ported literally; the body grows an
   * `fa::vector<WeakSet<UserEntity>>` through the already-generic `resize()`
   * plus a per-slot `InitializeLocalSelectionSet()` call.
   */
  class SelectionDragger : public ISelectionDragger
  {
  public:
    /**
     * Seeds dragger runtime state from current session cursor world/screen lanes, falling back to the global invalid
     * vector when world cursor data is not available.
     */
    SelectionDragger(CameraImpl* camera, CWldSession* session);

    ~SelectionDragger() override;

    /**
     * Runs dragger cleanup and conditionally frees this object when bit 0 of
     * `deleteFlags` is set.
     */
    SelectionDragger* DeleteWithFlag(std::uint8_t deleteFlags) noexcept;

    /**
     * Forwards the release event through this dragger's own `DragMove`, then either releases the click-selection path
     * (dragger inactive) or resolves a new session selection from the entities the drag volume covers: with Shift held.
     */
    void DragRelease(const SMauiEventData* eventData) override;

    [[nodiscard]] virtual CGeomSolid3 BuildSelectionSolid() const = 0;

    [[nodiscard]] virtual bool HasActiveSelectionDrag() const = 0;

  public:
    // +0x00 vptr and +0x04 `WeakObject::weakLinkHead_` belong to the
    // `ISelectionDragger`/`IMauiDragger` bases; this class starts at +0x08.
    CWldSession* mSess; // +0x08
    CameraImpl* mCam;   // +0x0C
    float mX0;          // +0x10
    float mY0;          // +0x14
    moho::math::Vector3f mPos; // +0x18
  };

  SCFA_LAYOUT_ASSERT(offsetof(SelectionDragger, mSess) == 0x08, "SelectionDragger::mSess offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(SelectionDragger, mCam) == 0x0C, "SelectionDragger::mCam offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(SelectionDragger, mX0) == 0x10, "SelectionDragger::mX0 offset must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(SelectionDragger, mY0) == 0x14, "SelectionDragger::mY0 offset must be 0x14");
  SCFA_LAYOUT_ASSERT(offsetof(SelectionDragger, mPos) == 0x18, "SelectionDragger::mPos offset must be 0x18");
  SCFA_LAYOUT_ASSERT(sizeof(SelectionDragger) == 0x24, "SelectionDragger size must be 0x24");

  /**
   * Rubber-band (screen-rectangle) selection dragger.
   */
  class SelectionDragger2D : public SelectionDragger
  {
  public:
    /**
     * Initializes 2D dragger tail state and seeds drag-end screen coordinates
     * to the global invalid-screen sentinel value.
     */
    SelectionDragger2D(CameraImpl* camera, CWldSession* session);

    /**
     * Derived-destructor body for the 2D selection dragger: clears the global `sSelectionBrackets` weak-set via the
     * full-range erase path.
     */
    ~SelectionDragger2D() override;

    /**
     * Scalar-deleting-destructor variant for `SelectionDragger2D` — delegates to the implicit base/derived destructor
     * chain and conditionally releases the object's heap storage when bit 0 of `deleteFlags` is set.
     */
    SelectionDragger2D* DeleteWithFlag(std::uint8_t deleteFlags) noexcept;

    /**
     * Tracks one pointer-drag step: stores the current cursor position as the drag-end corner, latches `mStretch` once
     * the drag exceeds the click threshold.
     */
    void DragMove(const SMauiEventData* eventData) override;

    /**
     * Draws the rubber-band rectangle: one translucent black fill quad over the canonicalized drag rectangle, then four
     * 2-pixel white border bars around it. Draws nothing until the drag has stretched past the click threshold.
     */
    void Render(CD3DPrimBatcher* batcher) override;

    /**
     * Builds one world-space selection solid by sorting current drag start/end screen coordinates into a canonical
     * rectangle and unprojecting it through the active camera view.
     */
    [[nodiscard]] CGeomSolid3 BuildSelectionSolid() const override;

    /**
     * Returns whether the drag stretched far enough to produce a selection
     * volume.
     */
    [[nodiscard]] bool HasActiveSelectionDrag() const override;

  public:
    std::uint8_t mStretch; // +0x24
    std::uint8_t pad_0025[3];
    float mX1; // +0x28
    float mY1; // +0x2C
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(SelectionDragger2D, mStretch) == 0x24,
    "SelectionDragger2D::mStretch offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SelectionDragger2D, mX1) == 0x28, "SelectionDragger2D::mX1 offset must be 0x28");
  SCFA_LAYOUT_ASSERT(offsetof(SelectionDragger2D, mY1) == 0x2C, "SelectionDragger2D::mY1 offset must be 0x2C");
  SCFA_LAYOUT_ASSERT(sizeof(SelectionDragger2D) == 0x30, "SelectionDragger2D size must be 0x30");

  /**
   * Volumetric (world-space) selection dragger, used whenever
   * `moho::ui_DragSelect2D` is false. Where `SelectionDragger2D` drags a
   * screen-space rectangle, this class drags a capsule/box between two
   * world-space points and highlights it with terrain decals instead of a
   * screen-space rubber band.
   *
   * The two `WeakPtr<CWldTerrainDecal>` lanes below were previously modelled as
   * four opaque dwords (`field_0x34`..`field_0x40`) because the earlier pass
   * could not tell a weak-reference pair from two independent scalars.
   * `SetTextures` settles it: every read of `+0x34`/`+0x3C` in both this
   * class's bodies is the `p ? p - 4: 0` null-checked downcast MSVC emits for a
   * base-subobject-to-derived conversion - a generic node relink that upcasts
   * its argument with `p ? p + 4: 0`, unlinks the node from its previous
   * owner's chain, and pushes it onto the new owner's head slot. That is
   * exactly `moho::WeakPtr<T>::ResetFromOwnerLinkSlot`, and the +4 owner-link
   * offset is `CWldTerrainDecal::mLinkHead`.
   *
   * Its only programmer-written statements are the two decal hand-backs and the
   * `sSelectionBrackets` clear; the weak-lane drains.
   */
  class SelectionDragger3D : public SelectionDragger
  {
  public:
    /**
     * Chains the `SelectionDragger` base constructor, installs this class's own vtable, clears the stretch/active latch
     * and the pending drag-end world position (seeded to the shared invalid-vector sentinel).
     */
    SelectionDragger3D(CameraImpl* camera, CWldSession* session);

    /**
     * Derived-destructor body for the 3D selection dragger: hands both highlight decals back to the cached decal
     * manager (the land `WldTerrainDecalType_Albedo` lane first, then the water `WldTerrainDecalType_WaterAlbedo`.
     */
    ~SelectionDragger3D() override;

    /**
     * Scalar-deleting-destructor variant for `SelectionDragger3D` — delegates to the base/derived destructor chain and
     * conditionally releases the object's heap storage when bit 0 of `deleteFlags` is set.
     */
    SelectionDragger3D* DeleteWithFlag(std::uint8_t deleteFlags) noexcept;

    /**
     * Tracks one pointer-drag step of the volumetric selection dragger: latches `mStretch` once the cursor passes the
     * click threshold, unprojects the cursor onto the terrain surface, and - on the first valid sample.
     */
    void DragMove(const SMauiEventData* eventData) override;

    /**
     * Lazily creates this dragger's two terrain highlight decals - one `WldTerrainDecalType_Albedo` for land and one
     * `WldTerrainDecalType_WaterAlbedo` for water, so the highlight paints on both surfaces.
     */
    void SetTextures();

    /**
     * Empty override - the 3D dragger draws its highlight through terrain
     * decals updated by `DragMove`, not through the shared prim batcher.
     */
    void Render(CD3DPrimBatcher* batcher) override;

    /**
     * Builds one oriented world-space capsule/box between the inherited `mPos` and `mDragEndPos`, aligned to the active
     * camera's heading via `COORDS_Orient`/`MultQuadVec`, and wraps it in a `CGeomSolid3`.
     */
    [[nodiscard]] CGeomSolid3 BuildSelectionSolid() const override;

    /**
     * Returns whether the drag latched active (`mStretch`) and the current
     * cursor world position is valid.
     */
    [[nodiscard]] bool HasActiveSelectionDrag() const override;

  public:
    std::uint8_t mStretch; // +0x24
    std::uint8_t pad_0025[3];
    moho::math::Vector3f mDragEndPos; // +0x28

    /**
     * The land-surface highlight decal (`WldTerrainDecalType_Albedo`), held
     * weakly: the decal is owned by the decal manager, and this lane is only
     * an observer that the decal's own teardown can blank.
     */
    WeakPtr<CWldTerrainDecal> mAlbedoDecal; // +0x34

    /**
     * The water-surface highlight decal (`WldTerrainDecalType_WaterAlbedo`).
     * Both decals carry the same texture and the same transform; only `mType`
     * differs, so the highlight paints over land and water alike.
     */
    WeakPtr<CWldTerrainDecal> mWaterAlbedoDecal; // +0x3C

    /**
     * Highlight texture shared-pointer lane, owned by this dragger.
     *
     * The earlier `SharedPtrRaw<CD3DDynamicTextureSheet>` model predates that
     * evidence; `GetTexture`'s return type is
     * `boost::shared_ptr<RD3DTextureResource>`
     * (`ID3DDeviceResources:: TextureResourceHandle`). Both models are 8 bytes,
     * so the layout is unchanged.
     */
    std::shared_ptr<RD3DTextureResource> mHighlightTexture; // +0x44

    /**
     * Cached decal manager for this dragger's owning terrain resource
     * (`session->mWldMap->mTerrainRes->GetDecalManager()`), populated once by
     * the constructor and used by `DragMove` and the derived destructor to
     * create/update/destroy the highlight decals above.
     */
    IDecalManager* mDecalManager; // +0x4C
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(SelectionDragger3D, mStretch) == 0x24,
    "SelectionDragger3D::mStretch offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SelectionDragger3D, mDragEndPos) == 0x28,
    "SelectionDragger3D::mDragEndPos offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SelectionDragger3D, mAlbedoDecal) == 0x34,
    "SelectionDragger3D::mAlbedoDecal offset must be 0x34"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SelectionDragger3D, mWaterAlbedoDecal) == 0x3C,
    "SelectionDragger3D::mWaterAlbedoDecal offset must be 0x3C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SelectionDragger3D, mHighlightTexture) == 0x44,
    "SelectionDragger3D::mHighlightTexture offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SelectionDragger3D, mDecalManager) == 0x4C,
    "SelectionDragger3D::mDecalManager offset must be 0x4C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SelectionDragger3D) == 0x50, "SelectionDragger3D size must be 0x50");

  /**
   * Builds the selectable user-entity weak-set currently covered by one active
   * selection dragger.
   */
  void CollectSelectionDraggerEntities(WeakSet<UserEntity>& outSelection, SelectionDragger& dragger);
} // namespace moho
