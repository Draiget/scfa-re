// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include "scfa/core/containers/FastVector.h"
#include "moho/ui/IUIManager.h"

namespace moho
{
  class CUIManager final : public IUIManager
  {
  public:
    /**
     * Initializes inline-storage vectors, cursor-link state, and defaults.
     */
    CUIManager();

    ~CUIManager() = default;

    /**
     * Core UI-manager teardown for cursor-link and frame shared-ownership lanes.
     */
    void DestroyCore();

    /**
     * Full deleting-destructor behavior before object deallocation.
     */
    void DeleteDtor();

    bool Init() override;

    /**
     * Registers one input window for wx event-handler routing plus one host
     * window used for client-size driven UI frame initialization.
     */
    int AddFrame(ShellWindow* inputWindow, ShellWindow* eventHostWindow) override;

    bool SetNewLuaState(LuaPlus::LuaState* state) override;

    [[nodiscard]] bool HasFrames() const override;

    void ClearFrames() override;

    void UpdateFrameRate(float deltaSeconds) override;

    [[nodiscard]] bool DoBeat() override;

    void SetMinimized(bool minimized) override;

    void ClearChildren(int frameIdx) override;

    void OnResize(int frameIdx, int width, int height) override;

    void SetUIControlsAlpha(float alpha) override;

    [[nodiscard]] float GetUIControlsAlpha() const override;

    void SetCursor(CMauiCursor* cursor) override;

    [[nodiscard]] CMauiCursor* GetCursor() const override;

    void ValidateFrame(int frameIdx) override;

    void RenderFrames(int head, CD3DPrimBatcher* primBatcher) override;

    void DrawUI(int head, CD3DPrimBatcher* primBatcher) override;

    void DrawHead(int head, CD3DPrimBatcher* primBatcher) override;

    void GetControlAtCursor(int* outViewport, float* outX, float* outY, CMauiControl** outControl) override;

    void DumpControlsUnderMouse() override;

    void DebugMouseOverControl(CD3DPrimBatcher* primBatcher) override;

  private:
    /**
     * Added in our engine implementation (lua_IncrementalGC): Init, SetNewLuaState and ClearFrames store
     * `mLuaState` directly there. The outgoing state stops being frame-driven, so its allocations pace it again.
     */
    void SetFrameLuaState(LuaPlus::LuaState* state);

  public:
    std::uint32_t mUnknown04 = 0;                                // +0x04
    scfa::fastvector_n<std::shared_ptr<CMauiFrame>, 2> mFrames;  // +0x08
    WeakPtr<CMauiCursor> mCursor;                                // +0x28
    LuaPlus::LuaState* mLuaState = nullptr;                      // +0x30
    std::uint32_t mUnknown34 = 0;                                // +0x34
    scfa::fastvector_n<ShellWindow*, 2> mInputWindows;           // +0x38
    scfa::fastvector_n<ShellWindow*, 2> mHostWindows;            // +0x50
    float mUIControlsAlpha = 1.0f;                               // +0x68
    float mUnknown6C = 0.0f;                                     // +0x6C
    float mGCTime = 0.0f;                                        // +0x70
    std::uint32_t mUnknown74 = 0;                                // +0x74
  };

  SCFA_LAYOUT_ASSERT(sizeof(CUIManager::mFrames) == 0x20, "moho::CUIManager::mFrames size must be 0x20");
  SCFA_LAYOUT_ASSERT(sizeof(CUIManager::mInputWindows) == 0x18, "moho::CUIManager::mInputWindows size must be 0x18");
  SCFA_LAYOUT_ASSERT(sizeof(CUIManager::mHostWindows) == 0x18, "moho::CUIManager::mHostWindows size must be 0x18");

  SCFA_LAYOUT_ASSERT(sizeof(CUIManager) == 0x78, "moho::CUIManager size must be 0x78");
} // namespace moho
