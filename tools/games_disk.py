#!/usr/bin/env python3
"""The diskette the board runs games from (docs/bench.md, "Games").

    python tools/games_disk.py [--omega] [OUT.dsk]      (build/games/games.dsk)

A 400 KB single-sided diskette for ROM-B: a system diskette of the
emulator's with two games of the software collection on it:

  BIRDS.SAV                 sound from its first second
  SABOT2.SAV, SABOT2.DAT    Saboteur 2, the 1991 build (the collection's
                            software/games/sabot2/omega): the one that
                            reads the joystick on the МС 7007's port, and
                            works through the memory dispatcher's banks.
                            The 1990 build, on the ОСА diskettes, never
                            reads the port.

The system: by default the DEC RT-11 SJ diskette of the emulator's
ms0515-run, the smallest there is (the monitor, SWAP, TT, DZ and a start
file of one line, `SET TT QUIET`); with --omega the Omega kit's system
diskette of the emulator's tests (test_vvv_system.dsk), which carries
EX.SYS, the RAM-disk module's handler - the diskette of the module's run
(docs/map.md, step 6; build/games-omega/games.dsk).

Nothing of it is kept in this repository.  Where the parts are:

    MS0515_EMULATOR_DIR  the emulator (../ms0515)
    MS0515_DISK          its ms0515-disk (<emulator>/package/ms0515-disk[.exe])
    MS0515_SOFTWARE      the collection (../ms0515-software)
"""
import os
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GAMES = ("BIRDS.SAV", os.path.join("sabot2", "omega", "SABOT2.SAV"), os.path.join("sabot2", "omega", "SABOT2.DAT"))
# the module run's diskette has Saboteur 2 first: where BIRDS.SAV lies, and
# so how long the run reads it, is that diskette's
OMEGA_GAMES = GAMES[1:] + GAMES[:1]


def system_path(emulator, omega):
    """The system diskette a games diskette starts from, in the emulator's tree."""
    if omega:
        return os.path.join(emulator, "src", "lib", "tests", "disks", "originals", "test_vvv_system.dsk")
    return os.path.join(emulator, "src", "tools", "run", "assets", "system.dsk")


def places(omega=False):
    emulator = os.environ.get("MS0515_EMULATOR_DIR", os.path.join(ROOT, "..", "ms0515"))
    exe = ".exe" if os.name == "nt" else ""
    tool = os.environ.get("MS0515_DISK", os.path.join(emulator, "package", "ms0515-disk" + exe))
    software = os.environ.get("MS0515_SOFTWARE", os.path.join(ROOT, "..", "ms0515-software"))
    system = system_path(emulator, omega)
    files = [os.path.join(software, "software", "games", name) for name in (OMEGA_GAMES if omega else GAMES)]
    for path in [tool, system] + files:
        if not os.path.exists(path):
            raise SystemExit(f"no {path}: see the script's first lines")
    return tool, system, files


def make(out, omega=False):
    """Write the diskette to out; return its directory as ms0515-disk lists it."""
    tool, system, files = places(omega)
    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
    shutil.copyfile(system, out)
    subprocess.run([tool, "put", out] + files, check=True, stdout=subprocess.DEVNULL)
    return subprocess.run([tool, "dir", out], check=True, capture_output=True, text=True).stdout


def main(argv):
    omega = "--omega" in argv[1:]
    rest = [a for a in argv[1:] if a != "--omega"]
    out = rest[0] if rest else os.path.join(ROOT, "build", "games", "games.dsk")
    print(make(out, omega).rstrip())
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
