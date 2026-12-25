"""tools/games_disk.py: the system diskette each kind starts from, and the
module run's diskette made again byte for byte (docs/map.md, step 6)."""
import hashlib
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import games_disk  # noqa: E402

# build/games-omega/games.dsk of the module's runs since 2026-11-15
OMEGA_SHA256 = "3c4b00ed45b205ed264fa71ae70b4bfa6eac7d0d7167c206f61460d33fe4f0e1"


def have_parts():
    try:
        games_disk.places(omega=True)
    except SystemExit:
        return False
    return True


class Places(unittest.TestCase):
    def test_systems(self):
        self.assertEqual(games_disk.system_path("EMU", omega=False),
                         os.path.join("EMU", "src", "tools", "run", "assets", "system.dsk"))
        self.assertEqual(games_disk.system_path("EMU", omega=True),
                         os.path.join("EMU", "src", "lib", "tests", "disks", "originals", "test_vvv_system.dsk"))


@unittest.skipUnless(have_parts(), "no emulator, ms0515-disk or collection beside (tools/games_disk.py)")
class OmegaDiskette(unittest.TestCase):
    def test_the_module_runs_diskette_again(self):
        with tempfile.TemporaryDirectory() as folder:
            out = os.path.join(folder, "games.dsk")
            games_disk.make(out, omega=True)
            with open(out, "rb") as f:
                self.assertEqual(hashlib.sha256(f.read()).hexdigest(), OMEGA_SHA256)


if __name__ == "__main__":
    unittest.main()
