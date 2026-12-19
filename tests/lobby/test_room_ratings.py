"""The new lobby orders visible rows without moving a player to another slot."""

from pathlib import Path
import unittest

from lupa.lua51 import LuaRuntime


class RoomRatings(unittest.TestCase):
    def test_rating_changes_and_scroll_preserve_slots(self):
        lua = LuaRuntime()
        scfa = Path(__file__).resolve().parents[2] / "data/scfa"
        lobby = (scfa / "lua/ui/lobby/lobby.lua").read_text(encoding="utf-8")
        lua.execute(lobby[lobby.index("function ScfaRatingOrder"):lobby.index("\nend", lobby.index("function ScfaRatingOrder")) + 4])
        lua.execute("""
            function import()
                return {Colors = {}, Scale = function(n) return n end,
                    SetVisible = function(row, visible) row.visible = visible end}
            end
        """)
        lua.execute((scfa / "modules/lua/ui/room/roomview.lua").read_text(encoding="utf-8") + """
            local players = {{Human=true, PL=500}, {Human=true, PL=900}}
            local view = setmetatable({
                api = {RatedSlotOrder = function() return ScfaRatingOrder(players, {}, 3) end},
                rows = {}, rowsArea = {Top = function() return 10 end}, rowPitch = 20,
                slotsShown = 2, slots = {top = 1, mark = {Update = function() end}}
            }, LobbyView)
            for i = 1, 3 do
                local row = {slot = i}
                row.Top = {Set = function(_, position) row.position = position end}
                view.rows[i] = row
            end
            view:PlaceRows()
            assert(view.rows[2].position() == 10 and view.rows[1].position() == 30)
            assert(not view.rows[3].visible)
            players[1].PL = 1000
            view.slots.top = 2
            view:PlaceRows()
            assert(not view.rows[1].visible and view.rows[2].position() == 10)
            assert(view.rows[3].position() == 30 and view.rows[3].visible)
            for i, row in ipairs(view.rows) do assert(i == row.slot) end
        """)
