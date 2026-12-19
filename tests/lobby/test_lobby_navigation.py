"""Exercise the launcher and room in Lua without a live FAF session."""

from pathlib import Path
import unittest

from lupa.lua51 import LuaRuntime


SCFA = Path(__file__).resolve().parents[2] / "data/scfa"
UI = SCFA / "modules/lua/ui"


class LobbyStartupTests(unittest.TestCase):
    def test_joined_menu_returns_without_leaving_and_confirms_guest_exit(self):
        lua = LuaRuntime()
        lua.execute("""
            local function noop() end
            local function control()
                return {Depth={Set=noop}, Destroy=function(self) if self.OnDestroy then self.OnDestroy() end end,
                    SetLabel=function(_, s) returnLabel=s end}
            end
            buttons, escapes, exits = {}, 1, 0
            local ui = setmetatable({
                Group=control, Rect=control, Colors={}, Cell=control, FrameUnits=function() return 1280,720 end,
                Button=function(_, label, click) buttons[label]=click; return control() end,
                Modal=function() return {panel={},Destroy=noop} end,
                PushEscapeHandler=function() escapes=escapes+1 end,
                PopEscapeHandler=function() escapes=escapes-1 end,
                OpenHostedMenu=function(_, back, confirm) switch=confirm end,
                ReturnToMenu=function() exits=exits+1 end,
                FindListedGame=function(uid) return {uid=uid} end,
            }, {__index=function() return noop end})
            function import() return ui end
            function FafOnline_Status() return {lobby='signedin',match='running',matchGame='1'} end
            function SetFrontEndData(_, target) pending=target end
            local players = {{Human=true,PlayerName='Host'}, {Human=true,PlayerName='Guest'}, {Human=false}}
            local info = {PlayerOptions={pairs=function() return ipairs(players) end},
                          Observers={pairs=function() return ipairs({{PlayerName='Observer'}}) end}}
            view = {root=control(),title={shown='Game'},match={state='open'},api={
                IsHost=function() return host end, IsSinglePlayer=function() return false end,
                GameInfo=function() return info end, NumSlots=function() return 12 end}}
            host=false
        """)
        lua.execute((UI / 'room/hostbrowser.lua').read_text(encoding='utf-8') + """
            Open(view)
            assert(returnLabel == 'Return to Lobby (2/12)' and not buttons['Close lobby'])
            buttons['Leave lobby']()
            buttons.Cancel()
            buttons['Return to Lobby']()
            assert(not view.browser and exits == 0 and escapes == 1 and not pending)
            Open(view)
            view.browser:Destroy() -- the host launches while we are browsing
            assert(not view.browser and exits == 0 and escapes == 1)
            Open(view)
            switch({uid='2',source='faf',title='Next',host='Other'})
            buttons['Leave and join']()
            assert(exits == 1 and escapes == 0 and pending.uid == '2')
            host, escapes, pending, buttons = true, 1, nil, {}
            Open(view)
            assert(buttons['Close lobby'] and not buttons['Leave lobby'])
            buttons['Close lobby']()
            buttons['Close lobby']()
            assert(exits == 2 and escapes == 0 and not pending)
        """)

    def test_hosted_launcher_keeps_room_and_routes_switches_through_confirmation(self):
        lua = LuaRuntime()
        lua.execute("""
            function import(path)
                if path:find('gamecards.lua', 1, true) then
                    return {WhyNotJoinable = function(g) if g.full then return 'Full' end end}
                end
                return {Low = function() return false end, Message = function() end}
            end
            function FafOnline_Status() return {match='running', matchGame='1', lobby='signedin'} end
            function FafOnline_Games() return {{uid='2', password=true}} end
            function FafOnline_ServerGames() return {{key='2', name='Server game', state='lobby'}} end
            function LOG() end
        """)
        lua.execute((UI / 'launcher/launcher.lua').read_text(encoding='utf-8') + """
            local returned, switched = 0, 0
            -- Stub only the window construction and painting. Use the launcher's real selection and join handlers.
            Build = function(menu)
                assert(menu.hosted and menu.root)
                menu.low, menu.online = false, {}
                menu.ShowPage = function(self, page) self.page = page; self:Refresh() end
            end
            RefreshOnline = function(menu) assert(menu.hosted) end
            Launcher.TakePendingJoin = function() error('must not consume a join while hosting') end
            local menu = OpenHostedMenu({}, function() returned = returned + 1 end,
                function(game) assert(game.uid == '2'); switched = switched + 1 end)
            assert(menu.page == 'online' and menu.lastStatus.match == 'running')
            assert(not menu:WatchReplay('example') and not menu:HostRequest({}))
            menu:JoinGame({uid='3', full=true})
            assert(switched == 0 and returned == 0)
            menu.online.selected = FindListedGame('2', false)
            assert(menu.online.selected.password)
            menu:JoinSelected()
            menu:JoinGame(FindListedGame('2', true))
            assert(switched == 2 and returned == 0)
            menu:JoinGame({uid='1'})
            assert(returned == 1)
        """)
