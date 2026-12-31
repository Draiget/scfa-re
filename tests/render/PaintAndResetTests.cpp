// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later

// What the game's own paint does with a device that wants a reset (Direct3D 9 after a change of the display, a swap
// chain that has to be made again), and with a reset that fails: `CD3DDevice::Paint` on a graphics device in main
// memory (tests/gal/RecordingDevice.h), into a view that only writes down what it is asked. SDL's dummy driver: no
// window is shown.

#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <vector>

#include <SDL3/SDL.h>

#include "../gal/RecordingDevice.h"

#include "moho/render/WRenViewport.h"
#include "moho/render/d3d/CD3DDevice.h"
#include "platform/Window.h"
#include "scfa/gal/Error.hpp"

namespace
{
  using Calls = std::vector<std::string>;
  using Readiness = moho::CD3DDevice::Readiness;

  class ListeningView final : public moho::WRenViewport
  {
  public:
    explicit ListeningView(
      Calls& calls
    )
      : WRenViewport(nullptr, "paint test", ShellSize(64, 64), false)
      , mCalls(calls)
    {}

    void D3DWindowOnDeviceInit(
      bool
    ) override
    {
      mCalls.push_back(makeFails ? "make fails" : "make");
      if (makeFails) {
        throw scfa::gal::Error("DeviceD3D12.cpp", 1, "no memory for a target");
      }
    }

    void D3DWindowOnDeviceRender() override
    {
      mCalls.push_back("draw");
    }

    void D3DWindowOnDeviceExit(
      bool
    ) override
    {
      mCalls.push_back("let go");
    }

    bool makeFails = false;

  private:
    Calls& mCalls;
  };

  class PaintAndReset : public testing::Test
  {
  protected:
    void SetUp() override
    {
      ASSERT_TRUE(SDL_SetHintWithPriority(SDL_HINT_VIDEO_DRIVER, "dummy", SDL_HINT_OVERRIDE));
      ASSERT_TRUE(platform::window::Init()) << SDL_GetError();
      view = std::make_unique<ListeningView>(calls);

      device = new scfa::gal::recording::RecordingDevice();
      scfa::gal::Device::Install(device);
      device->onPresent = [this] {
        calls.push_back("show");
      };
      device->onReset = [this](scfa::gal::DeviceContext&) {
        calls.push_back(resetFails ? "reset fails" : "reset");
        if (resetFails) {
          throw scfa::gal::Error("DeviceD3D9.cpp", 866, "the device can't be reset");
        }
        device->cooperativeLevel = 0;
      };

      renderer.mViewport = view.get();
      renderer.mReadiness = Readiness::Ready;
    }

    void TearDown() override
    {
      renderer.mViewport = nullptr;
      renderer.mReadiness = Readiness::None;
      scfa::gal::Device::DestroyInstance();
      view.reset();
      platform::window::Shutdown();
    }

    /**
     * What one paint of the window calls, in order.
     */
    Calls Paint()
    {
      calls.clear();
      renderer.Paint();
      return calls;
    }

    moho::CD3DDevice& renderer = *moho::D3D_GetDevice();
    scfa::gal::recording::RecordingDevice* device = nullptr; // Device's instance owns it
    std::unique_ptr<ListeningView> view;
    Calls calls;
    bool resetFails = false;
  };
} // namespace

TEST_F(
  PaintAndReset,
  AReadyDeviceShowsAndDraws
)
{
  EXPECT_EQ(Paint(), (Calls{"show", "draw"}));
  EXPECT_EQ(Paint(), (Calls{"show", "draw"}));
}

TEST_F(
  PaintAndReset,
  ALostDeviceIsLeftAlone
)
{
  device->cooperativeLevel = 2;
  EXPECT_TRUE(renderer.TakesTextures());
  EXPECT_EQ(Paint(), Calls{});
  EXPECT_EQ(renderer.mReadiness, Readiness::Ready);
  EXPECT_FALSE(renderer.TakesTextures());

  device->cooperativeLevel = 0;
  EXPECT_EQ(Paint(), (Calls{"show", "draw"}));
  EXPECT_TRUE(renderer.TakesTextures());
}

TEST_F(
  PaintAndReset,
  AResetThatSucceedsIsShownInTheSameFrame
)
{
  device->cooperativeLevel = 1;
  EXPECT_EQ(Paint(), (Calls{"let go", "reset", "make", "show", "draw"}));
  EXPECT_EQ(Paint(), (Calls{"show", "draw"}));
}

TEST_F(
  PaintAndReset,
  AFailedResetEndsTheFrameAndTheNextOneTriesAgain
)
{
  device->cooperativeLevel = 1;
  resetFails = true;
  EXPECT_EQ(Paint(), (Calls{"let go", "reset fails"}));
  EXPECT_EQ(Paint(), (Calls{"let go", "reset fails"})) << "one try a frame";

  device->cooperativeLevel = 2;
  EXPECT_EQ(Paint(), Calls{}) << "lost once more: nothing to try yet";

  device->cooperativeLevel = 1;
  resetFails = false;
  EXPECT_EQ(Paint(), (Calls{"let go", "reset", "make", "show", "draw"}));
  EXPECT_EQ(Paint(), (Calls{"show", "draw"}));
}

/**
 * The device is back, and what belongs to the window can't be made: it asks for no reset any more.
 */
TEST_F(
  PaintAndReset,
  ADeviceWhoseViewCouldNotBeMadeIsResetOnceMore
)
{
  device->cooperativeLevel = 1;
  view->makeFails = true;
  EXPECT_EQ(Paint(), (Calls{"let go", "reset", "make fails"}));
  EXPECT_EQ(Paint(), (Calls{"let go", "reset", "make fails"}));
  EXPECT_TRUE(renderer.RebindFailed());
  EXPECT_FALSE(renderer.TakesTextures());

  view->makeFails = false;
  EXPECT_EQ(Paint(), (Calls{"let go", "reset", "make", "show", "draw"}));
  EXPECT_EQ(Paint(), (Calls{"show", "draw"}));
}

/**
 * A change of the resolution or of the anti-aliasing binds the device outside a frame. A device that doesn't ask for a
 * reset afterwards had none left to draw with, and the picture stood still for good.
 */
TEST_F(
  PaintAndReset,
  AFailedResetOutsideAFrameIsMadeGoodByTheNextOne
)
{
  resetFails = true;
  EXPECT_FALSE(renderer.InitContext(device->GetDeviceContext()));
  EXPECT_EQ(renderer.mReadiness, Readiness::Failed);
  EXPECT_TRUE(renderer.RebindFailed()) << "the window's size waits for a device (APP_DeviceUnbound)";

  EXPECT_EQ(Paint(), (Calls{"let go", "reset fails"}));
  resetFails = false;
  EXPECT_EQ(Paint(), (Calls{"let go", "reset", "make", "show", "draw"}));
  EXPECT_EQ(renderer.mReadiness, Readiness::Ready);
  EXPECT_FALSE(renderer.RebindFailed());
}
