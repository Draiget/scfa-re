"""Exercise the launcher and room in Lua without a live FAF session."""

from pathlib import Path
import unittest

from lupa.lua51 import LuaRuntime


SCFA = Path(__file__).resolve().parents[2] / "data/scfa"
UI = SCFA / "modules/lua/ui"


class LobbyStartupTests(unittest.TestCase):
    def test_only_an_accepted_peer_join_prepares_the_room(self):
        lua = LuaRuntime()
        lua.execute("""
            function LOG() end
            function FafOnline_Status() return {loadedMod = 'faf'} end
            function FafOnline_Join() sent = true; return accepted, 'refused' end
            function FafOnline_JoinServer() return true end
            loads = 0
            function import(path)
                if path == '/scfa/modules/lua/ui/room/roomview.lua' then
                    loads = loads + 1
                    preparedAfterSend = sent
                    error('room unavailable')
                end
                return {Leave = function() return false end}
            end
        """)
        lua.execute((UI / "launcher/launcher.lua").read_text(encoding="utf-8") + """
            local launcher = setmetatable({Refresh = function() end}, Launcher)
            launcher:Join({uid = '1', source = 'server'})
            assert(loads == 0)
            accepted = false
            launcher:Join({uid = '2'})
            assert(loads == 0 and launcher.lastError)
            sent, accepted = false, true
            launcher:Join({uid = '3'})
            assert(loads == 1 and preparedAfterSend and not launcher.lastError)
        """)

    def test_new_room_paints_once_and_classic_defers_until_shown(self):
        lua = LuaRuntime()
        lua.execute("""
            function LOG() end
            local prop = setmetatable({Set = function() end}, {__call = function() return 100 end})
            function GetFrame()
                return setmetatable({SetNeedsFrameUpdate = function(self) ticker = self end},
                    {__index = function() return prop end})
            end
            function import()
                return setmetatable({
                    Colors = {}, Low = function() return false end, GetFromCurrentProfile = function() return classic end,
                    FrameUnits = function() return 1600, 900 end,
                    InvScaleNumber = function(n) return n end,
                }, {__index = function() return GetFrame end})
            end
        """)
        lua.execute((UI / "room/roomview.lua").read_text(encoding="utf-8") + """
            function LobbyView:BuildRows() end
            function LobbyView:BuildMap() self.mapCard = GetFrame() end
            function LobbyView:Refresh() paints = paints + 1 end
            local api = {GUI = GetFrame, IsHost = function() return false end,
                IsSinglePlayer = function() return false end}
            paints, classic = 0, false
            Create(api)
            assert(paints == 1)
            ticker:OnFrame(0.016)
            assert(paints == 1)
            ticker:OnFrame(0.3)
            assert(paints == 2)
            paints, classic = 0, true
            local room = Create(api)
            assert(paints == 0)
            room:SetClassic(false)
            assert(paints == 1)
        """)
