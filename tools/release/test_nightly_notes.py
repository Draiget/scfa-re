"""nightly_notes.py: what the notes of a release say to its players."""

import os
import sys
import unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import nightly_notes  # noqa: E402


class Notes(unittest.TestCase):
    def test_the_packages_for_newer_processors_are_named(self):
        newer = {"scfa-engine-1-x64-x86-64-v3.zip", "scfa-engine-1-linux-x64-x86-64-v3.tar.gz"}
        others = {"scfa-engine-1-x64.zip", "scfa-engine-1-linux-x64.tar.gz", "scfa-engine-1-macos-arm64.zip"}
        sums = "\n".join("%s  %s" % ("0" * 64, name) for name in newer | others)
        self.assertEqual(set(nightly_notes.for_newer_processors("1", sums)), {(name, "x86-64-v3") for name in newer})

    def test_the_notes_open_with_the_name_of_the_game_and_not_of_the_command(self):
        file = mock.mock_open()
        with (
            mock.patch.object(nightly_notes, "player_notes", return_value=["- A note."]),
            mock.patch("builtins.open", file),
        ):
            nightly_notes.write_player_notes("notes.md", "2026.12.011", "2026.12.010", "0" * 40)
        self.assertEqual(file().write.call_args.args[0], "## scfa-re 2026.12.011\n\n- A note.\n")

    def test_the_notes_say_what_a_player_of_the_mac_app_needs(self):
        app = nightly_notes.macos_app("1")
        unchecked = "\n".join(nightly_notes.macos_lines("1", app, False))
        self.assertIn("**Open Anyway**", unchecked)
        self.assertIn("https://support.apple.com/", unchecked)
        for harm in ("spctl", "xattr", "sudo", "quarantine"):  # never tell anybody to switch the protection off
            self.assertNotIn(harm, unchecked)
        self.assertNotIn("Open Anyway", "\n".join(nightly_notes.macos_lines("1", app, True)))
        self.assertIn("no Mac app", "\n".join(nightly_notes.macos_lines("1", "", False)))


if __name__ == "__main__":
    unittest.main()
