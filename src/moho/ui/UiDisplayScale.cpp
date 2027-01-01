// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "moho/ui/UiDisplayScale.h"

#include <cmath>
#include <exception>

#include "scfa/core/utils/Logging.h"
#include "lua/LuaObject.h"
#include "moho/app/AppRuntimeTypes.h"
#include "moho/app/FrameSpaces.h"
#include "moho/lua/CScrLuaInitForm.h"
#include "moho/lua/CScrLuaObjectFactory.h"
#include "moho/console/CConCommand.h"
#include "moho/ui/CUIManager.h"
#include "moho/ui/UiPlacement.h"
#include "platform/Window.h"
#include "platform/shell/window.h"

namespace moho
{
  bool ui_EngineUnits = true;
}

namespace
{
  moho::TConVar<bool> gTConVar_ui_EngineUnits(
    "ui_EngineUnits",
    "Interface size is done by the engine: Lua lays the interface out in units, and the engine draws each as so many "
    "pixels; off, Lua multiplies the sizes that go through its layout helpers",
    &moho::ui_EngineUnits
  );

  /**
   * The scale the UI's Lua was last given (GetDisplayScale or OnDisplayScaleChanged); 0 before.
   */
  float sReportedScale = 0.0f;

  /**
   * The `ui_EngineUnits` that the interface was last laid out with.
   */
  bool sLaidOutInUnits = true;

  /**
   * Calls a function of uimain.lua, if it is there.
   */
  template <typename... Arguments>
  void CallUiMain(
    LuaPlus::LuaState* const state,
    const char* const name,
    const Arguments... arguments
  )
  {
    if (state == nullptr) {
      return;
    }
    try {
      const LuaPlus::LuaObject uiMain = moho::SCR_Import(state, "/lua/ui/uimain.lua");
      const LuaPlus::LuaObject callback = uiMain[name];
      if (!callback.IsFunction()) {
        return;
      }
      LuaPlus::LuaFunction<void> function(callback);
      function(arguments...);
    } catch (const std::exception& exception) {
      scfa::Warnf(
        "Error running '/lua/ui/uimain.lua:%s': %s", name, exception.what() != nullptr ? exception.what() : ""
      );
    }
  }

  /**
   * The scale of the display the main window is on; before that window exists (the menus' Lua
   * starts early), the primary display's. The interface is a part of the picture, so a picture that is enlarged itself
   * (issue #879) leaves less of it to do.
   */
  [[nodiscard]] float CurrentDisplayScale()
  {
    platform::window::Handle window = nullptr;
    if (moho::sMainWindow != nullptr) {
      window = platform::window::FromNativeHandle(reinterpret_cast<void*>(moho::sMainWindow->GetHandle()));
    }
    return moho::APP_ScreenSpaces().ScaleInPicture(platform::window::DisplayScale(window));
  }
} // namespace

float moho::UI_GetDisplayScale()
{
  sReportedScale = CurrentDisplayScale();
  return sReportedScale;
}

void moho::UI_NoteDisplayScale(
  LuaPlus::LuaState* const state
)
{
  const float scale = CurrentDisplayScale();
  if (sReportedScale == 0.0f) {
    // Lua never asked (FAF's Lua without scfa-re's hooks): nothing to tell it.
    sReportedScale = scale;
    return;
  }
  if (ui_EngineUnits != sLaidOutInUnits) {
    sLaidOutInUnits = ui_EngineUnits;
    CallUiMain(state, "OnEngineUnitsChanged");
  }
  if (std::fabs(scale - sReportedScale) < 0.001f) {
    return;
  }
  scfa::Logf(
    "UI: the display scale is now %.2f (was %.2f)", static_cast<double>(scale), static_cast<double>(sReportedScale)
  );
  sReportedScale = scale;
  CallUiMain(state, "OnDisplayScaleChanged", static_cast<double>(scale));
}

int moho::UI_InterfaceSizeForLua(
  lua_State* const luaContext
)
{
  LuaPlus::LuaState* const state = SCR_ResolveBindingState(luaContext);
  lua_State* const L = state->m_state;
  if (lua_gettop(L) > 1) {
    luaL_error(L, "ScfaUi_InterfaceSize([pixels]) takes a number or nothing");
  }
  const auto set = [](const float pixels) {
    if (pixels == UI_PixelsPerUnit()) {
      return;
    }
    if (g_UIManager != nullptr) {
      g_UIManager->SetPixelsPerUnit(pixels);
    } else {
      UI_SetPixelsPerUnit(pixels);
    }
  };
  if (!ui_EngineUnits) {
    if (lua_gettop(L) == 1) {
      set(1.0f); // switched off while it was another: Lua multiplies from here on
    }
    if (UI_PixelsPerUnit() == 1.0f) {
      lua_pushnil(L);
      return 1;
    }
  }
  if (lua_gettop(L) == 1) {
    const auto pixels = static_cast<float>(luaL_checknumber(L, 1));
    if (!(pixels >= 0.25f && pixels <= 10.0f)) {
      luaL_error(L, "ScfaUi_InterfaceSize: 0.25 to 10 pixels");
    }
    set(pixels);
  }
  lua_pushnumber(L, UI_PixelsPerUnit());
  lua_pushboolean(L, ui_EngineUnits ? 1 : 0);
  return 2;
}
