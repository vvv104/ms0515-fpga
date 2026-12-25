# ms0515-fpga

The Elektronika MS 0515 rebuilt down to its circuits: the system module
НС4 (`3.858.420 Э3`) as a netlist of its chips, wired as the schematic and
the 1991 board wire them, each chip a model with its real pins.  Not an
emulator written in HDL - a copy of the board, tested against the emulator
(https://github.com/vvv104/ms0515) and against the chips' own dies where
those have been read.

From the one netlist come a MiSTer core for the DE10-Nano and two printed
boards to build: НС4 itself and the RAM-disk module (the 512 KB memory
expansion in XS1).

## How it is made

- **The board is the netlist.**  `netlist/` holds НС4 read out of the four
  Э3 sheets and the element list ПЭ3, checked against the bare board's
  scans (rev. 3А) and against Mick's independent tracing of its layers:
  every part, every pin, every net, with the sheet and zone it was read
  from.  The board's top-level RTL is generated from it
  (`tools/board.py`), never written by hand.  The module is read the same
  way from the plant's connection tables and the photos of a real one
  (`netlist/ext/`).
- **A chip is a module, pin for pin** (`rtl/chips/`, `docs/chips.md`).
  The К555/К1533/К531 parts are their datasheet's logic with its
  propagation delays; the large ones are built from their documents:
  - КР1807ВМ1, the processor - DEC's T-11 Engineering Specification,
    then held in lockstep against the gate-level model read off its die
    (`docs/t11.md`, `docs/t11-model.md`);
  - КР1818ВГ93, the diskette controller - its datasheet, compared with a
    model from its die (`docs/vg93.md`);
  - КР580ВИ53, ВВ51, ВВ55 (`docs/vi53.md`, `vv51.md`, `vv55.md`), the
    memories, the PROMs as read from real chips.
- **The keyboard is a machine too.**  The МС 7004 is its own netlist with
  КМ1816ВЕ48 running the keyboard's firmware (`docs/ms7004.md`,
  `docs/km1816ve48.md`), checked byte for byte and in its timings against
  anasana's emulator of the same firmware.
- **The emulator is a check, not a source** (`docs/plan.md`).  Nothing in
  the board comes from it; where the two agree, two models of different
  sources confirm each other, where they differ the documents decide.
- **Every disagreement is written down**: between the scans, the schematic,
  the board, the datasheets, the emulator - `docs/findings.md`.

## Where it stands

From `docs/baseline.md`, the last walk of the chain (2026-12-25):

- **In simulation** the board from power-on runs ROM-B and ROM-A's
  self-tests and boots the Omega kit and ОСА to their prompts, with the
  module the RAM disk (BIRDS run from EX0:), at the chips' typical delays
  and at both ends of their datasheets' spread; every DRAM read returns
  what was written.  85 tests: every chip against its function table, the
  processor in lockstep with the emulator, the board, the drive, the
  keyboard, the core's machine.
- **The core** fits a DE10-Nano (a third of its logic) and meets timing;
  on a real DE10-Nano it has passed the ROM's self-test to the console
  (2026-12-24).  The systems on hardware, the keyboard and the RAM disk
  there are next (`docs/plan.md`, 7e, "The first hour").
- **The printed boards** pass every check - the copper read back is the
  netlist, nothing left unconnected, DRC clean on НС4 - and have not been
  built.  The module is placed from photos and has its own open items.
- **Open**, among others: Э3 as drawn loses a race at D70, so the picture's
  first column comes out shifted on the model - the standard build is the
  fix found on real boards (D70.15 to ground), the core's menu has both;
  which КР565РУ7 is which on the module.  The full list: `docs/baseline.md`,
  "Open after this walk", and `docs/findings.md`.

## The ready files

The releases (https://github.com/vvv104/ms0515-fpga/releases) carry the
MiSTer core (`ms0515.rbf`) and both boards' Gerbers with their assembly
drawings.  `docs/release.md` says what to do with each - copying the core
to a MiSTer card, the core's menu, the order's parameters for a fab - and
how to make them again.

## Building and testing

What it takes: Conan 2 and CMake, a C++20 compiler (MSVC or gcc 13 are
the ones used), Python 3 with `numpy`, `scipy`,
`opencv-contrib-python-headless` and `pillow`, and the emulator's
repository beside this one (`../ms0515`, or `MS0515_EMULATOR_DIR`): its
core is the reference model the tests compare with.

```
conan create recipes/verilator --version 5.044 --build=missing
conan build . --build=missing
```

The first line builds Verilator from this repository's recipe, once; the
second builds every chip's test bench and the board and runs all the
tests (about half an hour on a workstation; six of them, labelled `slow`,
take most of it).  `docs/map.md` is the guide to everything else: what is
made from what, the chain of checks walked from the netlist to the boards,
and which steps a change asks for.  The bench that runs real software on
the board for minutes of its time: `docs/bench.md`.

CI (`.github/workflows/ci.yml`, Linux) checks the netlist, that the
generated files are current, builds with no warnings and runs every test
but the slow ones, of which a minute's cases instead - under a quarter of
an hour.  The rest of the chain (the board at its delay corners, the real
software, the core in Quartus, the boards in KiCad) is walked on a
workstation before a release.

## The documents

| | |
|---|---|
| `docs/map.md` | what is made from what, the chain of checks, when to run what |
| `docs/plan.md` | the stages, what each is for, its state |
| `docs/baseline.md` | the last walk of the chain, every step's result |
| `docs/findings.md` | every disagreement between the sources, settled or open |
| `docs/sources.md` | the documents, scans and threads it is read from |
| `docs/chips.md`, `t11*.md`, `vg93.md`, ... | the chips and their models |
| `docs/timing.md`, `analog.md` | the board's timing and its analogue parts |
| `docs/bench.md` | running software on the board in simulation |
| `docs/pcb/` | the printed boards: the fab, the parts, where to get them |
| `docs/release.md` | the ready files and how to make them |
| `CLAUDE.md` | the rules of the repository |

## Thanks

The board could be read only because others kept, scanned, traced and
shared what was left of the machine.  Where each one's work is used is
said in `docs/sources.md` and `docs/findings.md`.

- **Mick** (micklab.ru) - НС4 and НС5 traced layer by layer from the scans,
  and their P-CAD libraries: the independent reading the netlist is
  checked against.
- **Radon17** (zx-pk.ru) - the scans of НС4 rev. 3, the photos of his board, and the
  К556РТ12 PROMs of the video output read from a damaged НС4.
- **Xolod** (zx-pk.ru) - the same PROMs read earlier from another board.
- **anasana** (zx-pk.ru) - the memory expansion module's documents and connection
  tables, from which the module is built; Mick's libraries passed on; and
  portboard, the emulator of the МС 7004's firmware the keyboard is
  compared with.
- **Vslav** (https://github.com/1801BM1) - cpu11, the gate-level model of
  the КР1807ВМ1 / DC310 die, which settled where DEC's documents leave
  the processor open (run beside the model locally, nothing taken from
  it).
- **demyanenko-d** (FD1793_1818VG93) - the model of КР1818ВГ93 from its
  die, compared with the controller locally.
- **Alex_K** (zx-pk.ru) - the annotated listing of the МС 7004's firmware.
- **Frolov** - the photos of his НС4, held against the other boards
  wherever they depart from Э3 (C70, D70, the later change at VT1).
- **CodeMaster** (zx-pk.ru) - what survives of the «Процессор» plant's archive and its
  photos.
- **radon.su**, **tis.kz**, **bitsavers** - the plant's board scans, the
  machine's documentation, DEC's T-11 documents; A. V. Nefedov's catalogue
  for КР1807ВМ1.
- **Sorgelig** and the MiSTer project - Template_MiSTer, whose `sys/` the
  core uses unchanged (a submodule, under GPL-2.0).

## Related

- https://github.com/vvv104/ms0515 - the emulator, the reference model
- https://github.com/vvv104/ms0515-software - the systems and programs,
  the bootable diskette images

## License

This repository's sources, tools, netlists, boards and documentation are
released under the [MIT License](LICENSE) - use them freely, keep the
copyright notice with its link to this repository.

The core (`ms0515.rbf`) is built with Template_MiSTer's `sys/`
(`boards/de10nano/template`, a submodule), which is GPL-2.0: the core as
a whole is distributed on that license's terms.

The machine's ROMs, the МС 7004 keyboard's firmware and the video PROMs'
contents under `firmware/` (`ms0515-roma.rom`, `ms0515-romb.rom`,
`ms7004.rom`, `d13_kdrv.r12`, `d21_strv.r12`) are historical artifacts of
the Elektronika MS 0515, preserved here for the board to run them; they
are not covered by the license above and remain the property of their
respective authors.  The test ROMs of `firmware/tests/` are this
repository's own.
