// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Added in our engine implementation: a drag that a script starts has its points in the interface's units, also where
// it starts while the engine's own code for a 3D view counts in pixels (FAF's circle of an attack on the ground), and a
// drag of the engine's own has them in pixels there (moho/ui/UiPlacement.h).

#include <cstddef>
#include <optional>

#include <gtest/gtest.h>

#include "lua/LuaObject.h"
#include "lua/LuaPrimitives.h"
#include "moho/ui/UiPlacement.h"
#include "moho/ui/UiRuntimeTypes.h"

namespace
{
  class DragPlaces : public testing::Test
  {
  protected:
    void SetUp() override
    {
      moho::UI_SetPixelsPerUnit(1.5f);
    }
    void TearDown() override
    {
      moho::UI_SetSafeInsets({});
      moho::UI_SetPixelsPerUnit(std::nullopt);
      moho::UI_DragStarts();
    }
  };

  /**
   * Where a drag that runs finds the mouse when it is on pixel 300, 150.
   */
  [[nodiscard]] moho::SMauiMousePos DraggedTo()
  {
    moho::SMauiEventData event{};
    event.mMousePos.x = 300.0f;
    event.mMousePos.y = 150.0f;
    return moho::UI_EventForDrag(event).mMousePos;
  }

  /**
   * PostDragger(nil, 1, nil), as a script calls it.
   */
  void PostFromScript()
  {
    LuaPlus::LuaState state{LuaPlus::LuaState::LIB_BASE};
    lua_State* const L = state.GetCState();
    lua_pushcclosure(L, &moho::cfunc_PostDragger, 0);
    lua_pushnil(L);
    lua_pushnumber(L, 1);
    lua_pushnil(L);
    ASSERT_EQ(LuaCallProtected(L, 3, 0), 0) << lua_tostring(L, -1);
  }

  TEST_F(
    DragPlaces,
    AScriptsDragIsInUnitsWhileA3DViewCountsInPixels
  )
  {
    const moho::UiEventPlacement inPixels(nullptr);
    PostFromScript();
    EXPECT_FLOAT_EQ(DraggedTo().x, 200.0f);
    EXPECT_FLOAT_EQ(DraggedTo().y, 100.0f);
  }

  /**
   * The world view's event, and the engine's code for its picture inside it, as FAF's circle starts.
   */
  TEST_F(
    DragPlaces,
    AScriptsDragIsInTheLayoutOfTheControlThatGotTheEvent
  )
  {
    alignas(moho::CMauiControl) std::byte place[sizeof(moho::CMauiControl)]{}; // without placements nothing reads it
    {
      const moho::UiEventPlacement event(reinterpret_cast<const moho::CMauiControl*>(place));
      const moho::UiEventPlacement inPixels(nullptr);
      moho::UI_SetPixelsPerUnit(3.0f);
      PostFromScript();
      EXPECT_FLOAT_EQ(DraggedTo().x, 200.0f) << "as the event had it";
    }
    PostFromScript();
    EXPECT_FLOAT_EQ(DraggedTo().x, 100.0f) << "the event is over";
  }

  TEST_F(
    DragPlaces,
    AScriptsDragOutsideAnEventIsInUnits
  )
  {
    moho::UI_SetSafeInsets({30, 0, 0, 0}); // the units start beside a camera hole
    PostFromScript();
    EXPECT_FLOAT_EQ(DraggedTo().x, 180.0f);
    EXPECT_FLOAT_EQ(DraggedTo().y, 100.0f);
  }

  TEST_F(
    DragPlaces,
    TheEnginesOwnDragInA3DViewStaysInPixels
  )
  {
    PostFromScript();
    const moho::UiEventPlacement inPixels(nullptr);
    moho::UI_DragStarts();
    EXPECT_FLOAT_EQ(DraggedTo().x, 300.0f);
    EXPECT_FLOAT_EQ(DraggedTo().y, 150.0f);
  }
} // namespace
