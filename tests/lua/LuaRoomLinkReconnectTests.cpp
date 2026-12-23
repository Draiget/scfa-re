// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Reconnecting a native peer from the lobby screen's link column (data/scfa/modules/lua/ui/room/roomview.lua and
// ScfaNet_ReconnectPeer in src/moho/ui/NetLinksLua.cpp): only the seated player's link, other clicks keep the slot
// menu.
#include <fstream>
#include <iterator>
#include <string>
#include <string_view>
#include <gtest/gtest.h>

#include "LuaTestSupport.h"
#include "moho/lua/CScrLuaInitForm.h"

namespace
{
  class LuaRoomLinkReconnect : public scfa_lua_tests::LuaFixture
  {
  protected:
    void SetUp() override
    {
      std::ifstream in(std::string(SCFA_LAUNCHER_LUA_DIR) + "/../room/roomview.lua", std::ios::binary);
      ASSERT_TRUE(in.good());
      const std::string source{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
      Run(
        R"(
        local prop = setmetatable({Set = function() end}, {__call = function() return 100 end})
        local function control()
            return setmetatable({DisableHitTest = function() end}, {__index = function(_, key)
                if key ~= 'player' then return prop end -- an open seat's row has none
            end})
        end
        local widgets = setmetatable({
            Colors = {}, Scale = function(n) return n * 2 end,
            HitArea = function(c, handler) c.hit = handler; return control() end,
            Button = function(parent, label, onPress) local c = control() c.press = onPress return c end,
            Dropdown = function(anchor, items, pick) menu = {items = items, pick = pick} end,
        }, {__index = function() return control end})
        function import() return widgets end
      )" +
        source + R"(
        now = 100
        function GetSystemTimeSeconds() return now end
        players = {[2] = {Human = true, OwnerID = 42, PlayerName = 'Guest'}}
        peer = {id = '42', login = 'Guest', connected = true}
        view = setmetatable({
            api = {
                GameInfo = function() return {PlayerOptions = players} end,
                LocalPlayerID = function() return 1 end,
                IsSinglePlayer = function() return false end,
            },
            links = {mode = 'native', peers = {{id = '77', login = 'Other'}, peer}},
            OpenSlotMenu = function(self, slot) slotMenu = slot end,
            AddChat = function(self, name, text) chat = text end,
        }, LobbyView)
        function newRow(layout)
            local row = MakeSlotRow(view, {}, 2, layout or 'wide')
            row.player = players[2]
            return row
        end
        function click(x, layout, left)
            menu, slotMenu, requested, chat = nil, nil, nil, nil
            local row = newRow(layout)
            return row:hit({Type = 'ButtonPress', MouseX = x, Modifiers = {Left = left, Right = not left}})
        end
      )"
      );
    }
  };
} // namespace

TEST_F(
  LuaRoomLinkReconnect,
  TheBindingTakesOnlyAWholeTextId
)
{
  // The binding lives in the client's UI sources; the Linux sim-only test build has no such form.
  moho::CScrLuaInitForm* found = nullptr;
  for (auto* form = moho::SCR_UserLuaInitSet().mForms; form; form = form->mNextInSet) {
    if (form->mName && std::string_view(form->mName) == "ScfaNet_ReconnectPeer") {
      found = form;
      break;
    }
  }
  if (found == nullptr) {
    GTEST_SKIP() << "ScfaNet_ReconnectPeer is not linked into this build";
  }
  found->Run(&state);
  // No live peer: a well-formed ID asks and gets no link; the rest never reach the links.
  Run(R"(
    assert(ScfaNet_ReconnectPeer('42') == false)
    assert(ScfaNet_ReconnectPeer('42x') == false)
    assert(ScfaNet_ReconnectPeer('-1') == false)
    assert(ScfaNet_ReconnectPeer(42) == false)
  )");
}

TEST_F(
  LuaRoomLinkReconnect,
  OnlyReconnectsTheSelectedPeer
)
{
  // Requests are recorded instead of starting a network session.
  Run(R"(
    function ScfaNet_ReconnectPeer(id) requested = id; return true end
    local function check(layout, label)
        assert(view:LinkOf(players[2]) == label)
        assert(click(190, layout) and not slotMenu and not requested)
        assert(menu.items[1][1] == 'Reconnect')
        menu.pick(menu.items[1])
        assert(requested == '42')
        assert(string.find(chat, 'we wait for their next offer', 1, true))
        now = now + 15
    end
    check('wide', 'direct')
    -- The full client's ScfaNet_Links can come from NetDetailsLua instead of NetLinksLua.
    view.links.mode, view.links.links = 'peer', 'native'
    peer.path = 'direct'
    check('wideRated', 'direct')
    peer.path = 'relayed'
    check('wideRated', 'relay')
    view.links.mode, view.links.links = 'native', nil
    peer.path, peer.remoteType = nil, 'relay'
    check('narrow', 'relay')
    peer.connected = false
    check('wide', 'linking')
    -- A native link the engine dropped reports 'disconnected' (netlink LinkStateName has no failed state).
    assert(string.find(chat, 'Reconnect requested for Guest', 1, true))
    peer.state = 'disconnected'
    check('wide', 'linking')
    assert(string.find(chat, 'Guest is disconnected.', 1, true))
    assert(click(100))
    players[2] = {Human = true, OwnerID = 77, PlayerName = 'Other'}
    menu.pick(menu.items[1])
    assert(not requested)
  )");
}

TEST_F(
  LuaRoomLinkReconnect,
  OnlySuccessfulRequestsStartACooldownForThatPeer
)
{
  Run(R"(
    function ScfaNet_ReconnectPeer(id) requested = id; return accepted end
    local function retry()
        assert(click(100) and menu)
        menu.pick(menu.items[1])
    end
    accepted = false
    retry()
    assert(requested == '42' and chat == 'That player link is no longer available.')
    accepted = true
    retry()
    assert(requested == '42')
    now = now + 14.5
    peer.connected = false
    retry()
    assert(not requested and chat == 'Wait 1 s before retrying Guest.')
    local guest = players[2]
    players[2] = {Human = true, OwnerID = 77, PlayerName = 'Other'}
    retry()
    assert(requested == '77')
    players[2] = guest
    now = now + 0.5
    retry()
    assert(requested == '42')
  )");
}

TEST_F(
  LuaRoomLinkReconnect,
  AReplacedPeerWithTheSameNameCannotReceiveAStaleClick
)
{
  Run(R"(
    function ScfaNet_ReconnectPeer(id) error('unexpected reconnect') end
    assert(click(100) and menu)
    peer.id = '43'
    menu.pick(menu.items[1])
    assert(chat == 'That player link is no longer available.')
  )");
}

TEST_F(
  LuaRoomLinkReconnect,
  OtherClicksKeepSlotBehaviour
)
{
  Run(R"(
    function ScfaNet_ReconnectPeer(id) error('unexpected reconnect') end
    assert(not click(100, 'wide', true) and not slotMenu)
    local function slotClick(x, layout)
        assert(click(x, layout) and slotMenu == 2 and not menu)
    end
    slotClick(99)
    slotClick(216)
    slotClick(100, 'compact')
    view.links.peers[2] = nil
    slotClick(100)
    view.links.peers[2] = peer
    view.links.mode = 'adapter'
    slotClick(100)
    view.links.mode, view.links.links = 'peer', 'adapter'
    slotClick(100)
    view.links.mode, view.links.links = 'server', 'native'
    slotClick(100)
    view.links.mode, view.links.links = 'native', nil
    players[2].Human = false
    slotClick(100)
    players[2].Human, players[2].OwnerID = true, 1
    slotClick(100)
    players[2] = nil
    slotClick(100)
  )");
}

// The rows are refreshed on the frame after a seat changed hands. A press before that was meant for the player whom the
// row still shows: https://github.com/Draiget/scfa-re/issues/967
TEST_F(
  LuaRoomLinkReconnect,
  APressOnARowWhoseSeatChangedHandsDoesNothing
)
{
  Run(R"(
    function view:OpenPicker(kind) picker = kind end
    local row = newRow()
    local function press(control, button)
        slotMenu, picker = nil, nil
        control:hit({Type = 'ButtonPress', MouseX = 100, Modifiers = {[button] = true}})
        return slotMenu or picker
    end
    row.can = {color = true}
    assert(press(row, 'Right') == 2)
    assert(press(row.parts.swatch, 'Right') == 2)
    assert(press(row.parts.swatch, 'Left') == 'color')
    slotMenu = nil
    row.parts.menu.press()
    assert(slotMenu == 2)

    players[2] = {Human = true, OwnerID = 77, PlayerName = 'Other'}
    assert(not press(row, 'Right'))
    assert(not press(row.parts.swatch, 'Right'))
    assert(not press(row.parts.swatch, 'Left'))
    row.parts.menu.press()
    assert(not slotMenu)
  )");
}
