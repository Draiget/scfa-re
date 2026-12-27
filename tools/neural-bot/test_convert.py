#!/usr/bin/env python3
# scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
# Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
"""What convert.py makes of a player's orders and units (python -m unittest discover -s tools/neural-bot)."""

import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from convert import SCRIPT_ORDER, Converter  # noqa: E402

GAME = {"id": 1, "map": "", "armies": [{"army": 0, "team": 2}, {"army": 1, "team": 3}]}
TABLE = {
    "slots": {"acu": {"Teleporter": "Back"}},
    "toggles": {"radar": [3]},
    "fuel_time": {"plane": 500},
}


def converter(version=4):
    return Converter({"army": 0, "version": version}, GAME, {"name": "map"}, {}, 20, TABLE)


def own(uid=1, bp="tank", x=10.0, busy=0, work=0.0, state=None):
    row = [uid, bp, x, 0.0, 20.0, 100.0, 100.0, 1.0, busy, work]
    return row if state is None else row + [state]


def seen(conv, *rows, beat=20):
    return conv.observation({"beat": beat, "own": list(rows)})["units"]


class Orders(unittest.TestCase):
    def test_attack_move_is_one_order(self):
        place = {"ground": [30.0, 1.0, 40.0]}
        orders = converter().orders([
            {"op": "issue", "cmd": 7, "b": 3, "units": [1], "type": "Script", "clear": True, "target": place},
            {"op": "callback", "name": "AttackMove", "b": 3, "units": [1], "args": {"Clear": True}},
        ])
        self.assertEqual([o["type"] for o in orders if o["type"] != "clear"], ["attack_move"])
        self.assertEqual(orders[-1]["pos"], [30.0, 40.0])

    def test_an_order_taken_back_at_once_is_none(self):
        move = {"op": "issue", "cmd": 7, "b": 3, "units": [1], "type": "Stop"}
        self.assertEqual(converter().orders([move, {"op": "count", "cmd": 7, "delta": -1, "b": 4}]), [])
        self.assertEqual(len(converter().orders([move, {"op": "count", "cmd": 7, "delta": 1, "b": 4}])), 1)

    def test_an_enhancement_keeps_its_name(self):
        order = {"op": "issue", "cmd": 7, "b": 3, "units": [1], "type": "Script"}
        lua = {"TaskName": "EnhanceTask", "Enhancement": "Teleporter"}
        self.assertEqual([o.get("name") for o in converter().orders([dict(order, lua=lua)])], ["Teleporter"])
        self.assertEqual(converter(3).orders([order]), [])  # format 3 has no name

    def test_switches(self):
        conv = converter()
        info = {"op": "info", "b": 3, "unit": 1}
        pause = dict(info, key="SetPaused", value="true")
        orders = conv.orders([pause, pause, dict(info, key="ToggleScriptBit", value="3")])
        self.assertEqual([o["type"] for o in orders], ["pause", "toggle"])


class Views(unittest.TestCase):
    def test_idle_with_the_orders_known(self):
        conv = converter()
        idle = [u["idle"] for u in seen(conv, own(1), own(2, state={"order": 2}), own(3, state={"fire": 2}))]
        self.assertEqual(idle, [True, False, True])

    def test_idle_from_what_moves_in_format_3(self):
        conv = converter(3)
        seen(conv, own(1), own(2))
        idle = [u["idle"] for u in seen(conv, own(1), own(2, x=12.0), own(3, work=0.4))]
        self.assertEqual(idle, [True, False, False])

    def test_state_fields(self):
        state = {"cargo": 3, "heading": 1.57, "made": [2.0, 0.0], "used": [0.0, 25.0], "bits": 8, "fuel": 0.5}
        radar, plane = seen(converter(), own(1, "radar", state=state), own(2, "plane", state=state))
        self.assertEqual((radar["cargo"], radar["heading"]), (3, 1.57))
        self.assertEqual((radar["pm"], radar["pe"], radar["cm"], radar["ce"]), (2.0, 0.0, 0.0, 25.0))
        self.assertEqual((radar["toggles"], radar["toggles_on"]), ([3], [3]))
        self.assertEqual(plane["fuel_use_time"], 500)

    def test_an_enhancement_counts_once_it_is_finished(self):
        conv = converter()
        lua = {"TaskName": "EnhanceTask", "Enhancement": "Teleporter"}
        conv.orders([{"op": "issue", "cmd": 7, "b": 3, "units": [1], "type": "Script", "lua": lua}])
        for work in (0.5, 0.95):
            conv.watch_enhancements({"own": [own(1, "acu", work=work, state={"order": SCRIPT_ORDER})]})
        self.assertNotIn("enh", seen(conv, own(1, "acu", state={}))[0])
        conv.watch_enhancements({"own": [own(1, "acu", state={})]})
        self.assertEqual(seen(conv, own(1, "acu", state={}))[0]["enh"], ["Teleporter"])


if __name__ == "__main__":
    unittest.main()
