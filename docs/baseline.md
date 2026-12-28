# Baseline: the chain walked from the start

The last full walk of `docs/map.md`'s chain, step by step: the command,
the result, where the result is kept.  Nothing counts as passing that is
not in this file with its run.  The walk before it is kept below as
history.

## The release v1.2, 2026-12-28

`main` at 9aeca1c (pull request 7) and ee685ed on it, the emulator
`../ms0515` at its `main`, 3db7428.  Since v1.1 `rtl/parts/` changed
(ns4_video's sampling, the keyboard's table in a ROM and its keys held
together, the drive's cell, ee685ed's `fits()`) and tests of the board
were added, which asks for steps 4, 5 and 7 (`docs/map.md`, "When to
run what").  `rtl` 9b3919a, `firmware` 9e44dc5, `boards` 2e0ee41;
`netlist` defd912 and `kicad` 147795d are the release v1.0's: steps 1-3,
6 and 8 not walked.  Logs in `build/v1.2`.

| Step | State |
|---|---|
| 4. Chips and board, typical delays | pass, 85 of 85, 31.5 minutes; no compiler warning |
| 5. The board at min and max | pass, 85 of 85 each, 24 minutes each, `MS0515_BOARD_SV` the corner's; `board.py`'s four inputs nothing drives, as Э3 draws them, and no other warning.  Before ee685ed the corner builds, compiling the keyboard's module whole, showed MSVC's C4805 in Verilator's code of `fits()` |
| 7. The core | `ms0515.rbf` SHA-256 8fe34673...4de24, 25 minutes; 34 % of the ALMs (14 165 of 41 910), 29 % of the block memory; Setup Summary: every clock positive, the 120 MHz domain +0.587 ns, HDMI's 148.5 MHz +0.718 ns |
| The core on a DE10-Nano | the same file on the card (SHA-256 read back the same), Omega booted, `DIR EX0:` and mixed text with capitals and signs typed by character at the owner's own pace: every character as typed |
| The Gerbers, made again | from the release v1.0's boards and tools, untouched since |

The release's files come from this walk: the commit the tag names
changes nothing the core or the boards are made from.

## The release v1.1, 2026-12-25

`main` at 5adee2e (pull request 4), the emulator `../ms0515` at its
`main`, 3db7428 (the tree of bb762a1).  `rtl` 37d0d79 and `firmware`
9e44dc5 are the trees the walk below ran on, so its steps 1, 3, 5 and 6
stand; `boards/` changed since (7771e29, the sound 12 dB down), which
asks for steps 4 and 7 (`docs/map.md`, "When to run what").  `netlist`
defd912 and `kicad` 147795d are the release v1.0's: steps 2 and 8 not
walked.  CI (`.github/workflows/ci.yml`) green on the pull request and
on `main`.  Logs in `build/v1.1`.

| Step | State |
|---|---|
| 4. Chips and board, typical delays | pass, 85 of 85, 28 minutes; the build had MSVC's D9025 37 times (/Od beside /O2 on Verilator's run-once files, from the CI's change), since fixed: none |
| 7. The core | `ms0515.rbf` SHA-256 fc121ea5...17084, 24.5 minutes; 34 % of the ALMs (14 371 of 41 910), 29 % of the block memory; Setup Summary: every clock positive, the 120 MHz domain +0.528 ns, HDMI's 148.5 MHz +0.448 ns |
| The Gerbers, made again | НС4's 18 files and the module's 14 the release v1.0's but the line of the date they were made; the assembly drawings likewise but their CreationDate |

The release's files come from this walk: the commit the tag names
changes nothing the core or the boards are made from.

## The CPU as the die settles it, 2026-12-25

Steps 1 and 3-6 walked again after the КР1807ВМ1 change of 830605f
(`docs/t11-model.md`, "What the die settles": the services' order and
times, RTT's trace, -PF on two samples, READY a level).  Trees: `rtl`
37d0d79, `firmware` 9e44dc5; the emulator `../ms0515` at bb762a1 (branch
cpu-die-findings, the same CPU findings).  Steps 2, 7 and 8 not walked:
the netlist and the copper are untouched, and the core was not rebuilt -
`ms0515.rbf` of the release v1.0 still holds the CPU before the change.
Logs in `build/die-walk`.

| Step | State |
|---|---|
| 1. The netlist is consistent | pass; the tools' tests 278, OK (29 skipped) |
| 3. The generated files are current | pass; the four undriven inputs of the walk below |
| 4. Chips and board, typical delays | pass, 85 of 85, 27 minutes |
| 5. The corners | pass, 85 of 85 at min (25 minutes) and at max (24 minutes) |
| 6. The real software on the board | pass, as the walk below: every run to its prompt or to BIRDS, every DRAM read as written |

Step 6 (`build/die-walk/runs/<run>`, 30 s, the module 62 s):

| Run | Prompt | RAM differ | Video requests lost | READY slips |
|---|---|---|---|---|
| Omega typ, seeds 0-3 | «ОМЕГА SJ(S) V05.04» | 0 | 0 | 3 135 577..3 135 648 |
| Omega min, seeds 0-2 | the same | 0 | 0 | 3 136 047..3 136 152 |
| Omega max, seeds 1-3 | the same, the letters spoiled | 0 | 265 249..265 251 of 28 125 000 | 2 965 150 |
| ОСА typ, min, max | «ОСА Версия 1.0» | 0 | 0, 0, 411 964 | 1 765 343, 1 766 812, 1 745 746 |
| The core's drive (Omega, typ) | - | 0 blocks not as mounted, 0 differ | 0 | - |
| The module typ, min, max | BIRDS' opening squares from EX0: | 0 of some 90 million reads | 0, 0, 554 385 of 58 125 000 | 7 152 651, 7 153 463, 6 711 649 |

The READY rule of the die (a level, not a count of falls) leaves the
real software where it was: the slips of Omega at typ, seed 0, 3 135 577
against 3 135 588 before; every run matches the emulator's fetches as
far as before (1 913 352 for Omega and the module, 2 685 162 for ОСА at
typ).  The losses at max are those of the walk below (265 250, 411 957;
the module 535 932 there), the streaks in BIRDS' squares at max the
same open item.

## On a DE10-Nano, 2026-12-24

The first run on hardware (`docs/plan.md` 7e, "The first hour", item 2).
A Terasic DE10-Nano (P0496, SW10 as delivered, SW0-SW3 off), MiSTer
from Mr. Fusion v2.10 on the kit's 32 GB microSD, `ms0515.rbf` of the
release v1.0 (SHA-256 84da3d83...85cb7, built from the RTL of f88960c)
started by `bootcore=` in `MiSTer.ini` - no USB keyboard yet, so the
core's menu could not be opened; its defaults: ROM-B, 72 Hz, D70.15 on
GND, the МС 7004 inside the core.  No diskette.  HDMI to an ordinary
monitor with MiSTer's default `vsync_adjust=0` (the scaler's own output
mode): a picture at once.

Read off a phone's video of the screen, to 0.2 s, from the core's
first frame:

| Time | Screen |
|---|---|
| 0 | the white page: the core running |
| 1.0 s | «Электроника», «Тест ОЗУ», «Без дефектов:» - main 56, extra 56, display 16 Кбайт - «Тест ПЗУ», «Тест процессора», «Без дефектов» |
| 3.0 s | «Клавиатура готова» at the top: the МС 7004 model and its firmware answered the ROM |
| 4.0 s | «НГМД не готов - ПУЛЬТОВЫЙ режим», flashing yellow and red, with a loud tone |
| 9 s | the console: `172000` and `@` |

So the whole self-test passes on hardware: every RAM, the processor,
the keyboard (on the bench a stub answers instead, `docs/bench.md`),
and with no diskette the ROM goes to its console, as the machine does.
The keyboard's answer was not seen on the model with the МС 7004 in it;
here it is.

«Тест ПЗУ» has no «Без дефектов» under it, where the RAM and the
processor have: the ROM has none to print.  Its strings (ROM-B's file
from offset 034720 on) give the ROM test only «Дефект», on row 18, and the
processor test both «Дефект» and «Без дефектов»; the emulator's screen
is the same.

Open from this run:

1. The tone is loud: the core sends the speaker to HDMI at full scale.
2. The video info in MiSTer's menu (72 Hz, 262 lines) is unread: it
   needs a keyboard, as do the disk images and everything after item 2
   of the first hour.

**With a keyboard, 2026-12-27.**  The card made again: Mr. Fusion
v2.10, `ms0515.rbf` of v1.1 (SHA-256 the release's, fc121ea5...7084),
the six diskettes of ms0515-software `disks-2026.11.20-1` (each the
release's SHA-256) in `games/MS0515/`, ROM-A and ROM-B beside them.
A plain low-speed USB keyboard straight on the OTG adapter is never
enabled by the port ("Cannot enable", then the port powered off); a
high-speed flash drive and a Logitech Unifying receiver (full speed)
on the same adapter enumerate at once, so the port is sound and a
low-speed keyboard wants a hub.

- Item 2's video info: MiSTer's `video_info` showed nothing on the
  screen nor on the console; the menu's «Frame rate» does switch the
  mode - with integer scaling the picture is largest at 72 Hz,
  smallest at 50 Hz, between at 60 Hz, as 262, 312 and 260 lines
  give.  The figures stay unread.
- Item 3, the left edge: ОСА from `games.dsk`, `DIR`, screenshots by
  MiSTer itself (`echo screenshot > /dev/MiSTer_cmd`), 640 x 238, with
  «D70.15» on GND and then as drawn
  (`docs/evidence/d70-left-edge`, pictures 11 and 12).  They differ in
  766 points, all in points 1..16 of a line; one rule gives every one
  of them: the first word's first point shown twice, the rest of the
  word a point right, its 16th point lost.  From point 17 on the two
  frames are the same.  The core on hardware draws what the model drew
  (6b) - which is the model's answer again, not a real board's.

**The clock, 2026-12-28**, on the core of b4d91ce (SHA-256
296d1310...4acf): `devel.dsk` booted with ROM-B, `TIME` typed twice, the
second Enter a minute after the first by a stopwatch started on the
first.  The system's clock counts frames, 50 a second, so the frame
rate is the clock's gain:

| «Frame rate» | `TIME` | System seconds in a minute | Expected |
|---|---|---|---|
| 72 Hz (the default, E3) | 00:01:53, 00:03:18 | 85 | 85.9 (262 lines, 13.97 ms a frame) |
| 50 Hz | 00:07:22, 00:08:22 | 60 | 60 (312 lines, 20 ms) |

Each reading drops its fraction of a second, so a difference is good to
one second: 70.8 +- 0.8 Hz at the default, the 71.6 Hz of the model's
262 lines; 50 Hz exactly.  This stands for item 2's unread video info.
ОСА's clock does not run (`TIME` stays 00:00:00, in the emulator too);
that its monitor leaves the timer's interrupt off is an inference, not
read in its code.

**The RAM disk and a write, 2026-12-28** (item 8's module, item 7's
write), the same core: «RAM disk module» on in the menu, `omega-ex.dsk`
(Omega SJ(S) V05.04 with EX.SYS) booted with ROM-B, then
`INIT/NOQUERY EX0:`, `COPY BIRDS.SAV EX0:`, `DIR EX0:` (BIRDS.SAV 26
blocks, 982 free) and `COPY EX0:BIRDS.SAV DK:BIRDS2.SAV`.  The image
fetched from the card over the console (SHA-256 the same on both
sides, f662ec91...926a) lists BIRDS2.SAV at block 413, its directory
whole (`ms0515-disk dir`); BIRDS2.SAV, BIRDS.SAV and ms0515-software's
`software/games/BIRDS.SAV` are the same bytes (c6dde7f7...e69c).  The
module's RAM kept a file whole on hardware, and the core wrote a new
file into the card's image.

**Saboteur 2's load, 2026-12-28** (item 7), the same core, ROM-B, by a
stopwatch started with the Return after `SABOT2`.  On the very diskette
the model loaded it from (`build/games3/games.dsk`, DEC's RT11SJ and
DZ.SYS, SHA-256 d78df64b...31e5, put on the card as `games-model.dsk`):
the girl's title picture at about 1.8 s (the model: 1.79), the menu's
picture in its place at 24 s (the model: 24.75).  The board loads a
block a turn of the diskette, as the model does (open item 9 of the
walk below).  On ms0515-software's `games.dsk` (ОСА's MON8SJ and its
own DZ.SYS, SABOT2.DAT from block 218, not 183) the menu's picture came
at 26.96 s: another handler and another place on the diskette.

**Omega, the other systems, an hour, 2026-12-28**, the same core:

- Item 4: `omega-ex.dsk` with the module in, ROM-B: `DIR`, `SET SL ON`,
  a line typed, edited with the arrows and Backspace, taken, and called
  back by the up arrow - all as on the emulator.  With the module out
  the same diskette boots, and then no key is taken (F12, MiSTer's
  own, still is): EX.SYS's installation check writes the module's
  addresses, which without the green wire reach D9 and stop the
  keyboard's baud clock - what the model showed (open item 1 of the
  2026-11-05..06 walk).  Diskettes without EX.SYS (`games.dsk`,
  `devel.dsk`) keep the keyboard with the module out.
- Item 5: Mihin's OS-16SJ (`mihin.dsk`, ROM-B) boots and runs its
  startup (AutoTeacher's menu), `DIR` answers; Rodionov's RT15SJ
  (`rodionov.dsk`, ROM-A, which its terminal driver needs) boots past
  its copy protection into ROSA Commander v1.3.
- Item 8's hour: left in ROSA Commander for 59 minutes (MiSTer's own
  clock between two screenshots), then BLUE.SAV copied to EE by the
  commander; the image fetched from the card (eac1737f...9a17) holds EE
  at block 767, byte for byte BLUE.SAV.  The screen was not watched in
  between.

- Item 6, the keyboard (a Logitech MX Keys, ISO layout, through its
  Unifying receiver), on Omega at the prompt, screenshots by MiSTer:
  by character, ЛАТ, the digits, letters and signs of every row with and
  without Shift come as their caps say - letters capital without ВР and
  small with it (ФКС off), `$` and `^` drawn ¤ and ↑ by the machine's
  font, `` ` `` giving ' (no backtick on the МС 7004) and with Shift ~
  (the font's double stroke, the emulator's alike); РУС (right Alt) the
  ЙЦУКЕН rows small, with Shift capital, where capital Ъ is KOI-7's 177
  and rubs out the character before it; by position `]` is Ъ (`_`, with
  ВР a rubout); CapsLock (ФКС) turns the Latin letters' case over;
  Ctrl+U (СУ) kills the line; a key held repeats after a pause, the
  click on the repeats only.  The ISO keyboard's extra key by the left
  Shift is not in the core's table and gives nothing.  The МС 7004's
  lamps are not seen in the core.

The first hour is walked to its end; open: Manic Miner's diagonal.

## The walk of 2026-11-18..19

**Walked 2026-11-18..19** on commit f88960c (trees: `rtl` 3bdfc69,
`firmware` 9e44dc5 - neither changed by the walk); the emulator
`../ms0515` at 2a34d76.  One board (`docs/plan.md`, "One board"): Э3's
`ns4` in the standard build, the model's default.  The walk changed
`docs/map.md`'s step 6 alone (below); every log is in `build/walk`.

| Step | State |
|---|---|
| 1. The netlist is consistent | pass |
| 2. The netlist is the copper | pass: the counts of 2026-11-05 again, to the line |
| 3. The generated files are current | pass; four inputs nothing drives, as Э3 draws them |
| 4. Chips and board, typical delays | pass, 85 of 85 |
| 5. The corners | pass, 85 of 85 at min and at max |
| 6. The real software on the board | pass: ОСА and Omega to their prompts at typ, min and max, on the core's drive too; the module's RAM disk under Omega's EX.SYS to BIRDS run from it, at the three corners - after a first launch on the wrong diskette |
| 7. The core | pass: timing met, +0.464 ns at 120 MHz |
| 8. The printed boards | pass: both boards against the netlist and read back, 0 differences; DRC nothing unconnected, НС4 no error, the module 33 courtyard errors of the photos' placement |

1. **The netlist** (`netlist-*.log`, `tools-*.log`): `netlist.py check`,
   `check assembly`, `check ext` - no error.  The tools' tests: 278, OK
   under the system's Python (29 skipped) and under KiCad's (36
   skipped).
2. **The copper** (`step2-*.log`): the seven logs are those of
   2026-11-05 (`build/step2-*.log`) line for line - 1744 pins on pads,
   8 joined, 171 apart; Mick's reading: 1331 signal pins in both, 1042
   on a net of the same name, 20 differences, each with its line in
   `docs/findings.md` (two ours, fixed; eighteen ours standing, four of
   them read on Э3 at full resolution, `docs/evidence/mick-differences`);
   the copper 3362 pads, 503 nets.
3. **The generated files** (`step3-*.log`): every check exit 0.
   `board.py` warns of four nets nothing drives: `~D10.14` (К555ТМ9's
   D5), `~D70.13`, `~D70.14` (К555КП11's 4B, 4A), `~D89.18` (К555ИР23's
   D7) - inputs Э3 draws as stubs to nothing (`netlist/nets.csv`: open;
   D89.18 confirmed by the owner), single-pin nets in Mick's reading
   too; the model reads them as an open LS input, 1.
4. **Typical delays** (`build/walk-typ.log`): 85 of 85, 29 minutes.
5. **The corners** (`build/walk-min.log`, `walk-max.log`): 85 of 85 at
   each, 25 minutes each; the three corners built side by side.
6. **The real software** (`build/walk/runs/<run>`: `run.log`, the
   frames; every disk a fresh copy):
   - *Omega* (`test_vvv_system.dsk`), typ seeds 0-3, min 0-2, max 1-3,
     30 s: «ОМЕГА SJ(S) V05.04», `.SET TT QUIET`, the prompt; every
     DRAM read as written (`RAM: ... 0 differ`); video requests lost 0
     at typ and min, some 265 250 of 28 125 000 at max, the letters
     spoiled there (the design's margin, `docs/timing.md`; 246 450 on
     2026-11-06, the board then at 60 Hz).
   - *ОСА* (`test_osa_games.dsk`, ROM-A), typ, min, max, 30 s: «ОСА
     Версия 1.0», `.SET TT QUIET`, the prompt; 0 differ; lost 0 at typ
     and min, 411 957 at max.
   - *The core's drive* (`drive=logic`, Omega, typ): 0 blocks not as
     mounted on either drive, 0 differ between them.
   - *The module* (`run_board_ext`, 62 s).  First launched on
     `test_omega_games.dsk`: its start file asks for the date, and the
     typed commands went in as answers («Недопустимый ответ») - no
     RAM disk reached; `docs/map.md` named neither the diskette nor the
     keys, and now does.  Again on `build/games-omega/games.dsk` with
     `build/ext-omega/ex.keys`, as on 2026-11-15: `INIT/NOQUERY EX0:`,
     `COPY BIRDS.SAV EX0:` («Files copied»), `DIR EX0:` (BIRDS.SAV, 26
     blocks, 982 free) and `RUN EX0:BIRDS` - its opening squares - at
     typ, min and max; НС4's DRAM 0 differ of some 90 million reads;
     lost 0 at typ and min, 535 932 of 58 125 000 at max, where the
     squares carry the streaks of `docs/findings.md`'s open item.
7. **The core** (`step7-core.log`; `build/mister/output_files`): 0
   errors, 54 warnings (not gone through); 14 307 ALMs (34 %), 1 643 857
   block memory bits (29 %), 214 RAM blocks, 33 DSP blocks, 3 PLLs;
   setup slack on the 120 MHz domain +0.464 ns - the figures of plan 6a
   step 4 (2026-11-15) again.
8. **The printed boards** (`step8-*`): `pcb.py check` and `pcb_ext.py
   check` 0 differences; `readback.py` on `kicad/ns4.kicad_pcb` and on
   `build/pathfind/ns4-pathfind.kicad_pcb` 2436 pins, 16065 track pieces,
   819 vias, 635 groups, 0 differences; `readback.py ext` 624 pins, 2679
   pieces, 289 vias, 155 groups, 0 differences.  KiCad's DRC:
   - НС4: 0 errors, nothing unconnected; warnings 191 silkscreen on
     copper, 123 silkscreen overlaps, 167 dangling tracks and 11
     dangling vias - every one of these the locked 1991 copper (B.Cu 51,
     In1.Cu 51, In6.Cu 33, F.Cu 32), none of PathFinder's routing.
   - The module: nothing unconnected; errors 26 courtyards overlapping
     and 7 holes inside another part's courtyard - the placement read
     off the photos (parts as close as they stand there, C1 laid over a
     pad); warnings the silkscreen's alone (98 at the edge, 94 overlaps,
     18 on pads, none on a track).
   - Beyond the chain, `--schematic-parity`: НС4 413 warnings, all of the
     board being built from the netlist, not the schematic (199 symbols
     without a footprint, 199 pins without a schematic net, 11 mounting
     holes, the 4 chips in sockets); the module 0.
   `fab.py` was not run in this walk.

### Open after this walk

The open list of 2026-11-05..06 (below) is closed through: items 1-4
and 7-12 closed there; 5, the routing, done since (plan 8d-8f); 6, Э3's
board, decided 2026-11-15 (item 1 here).  What is open now, against
`docs/plan.md` and `docs/findings.md`:

1. Э3's race at D70 (plan 6b): as drawn the picture's left edge loses
   it on the model; kept as a record, its two picture tests may_fail.
2. Omega's EX.SYS on the core (plan 6a step 4, "Next").
3. Which КР565РУ7 is which on the module (plan 6a step 5): only a real
   board, buzzed out or with the chips off, tells.
4. The module's 33 courtyard errors (step 8): held against the photos
   place by place, 2026-12-25 - closed.  Every one is where the original's
   parts stand (`$MS0515_DATA/photos/module-holes/work/board_front.png`,
   10 px a mm): the К10-17 capacitors C13..C30 against the КР565РУ7's
   ends (the drawn bodies overlap 0.03..0.5 mm, C24 on D29 1.2 mm; on
   the photos they touch or lean on the chips); the С1-4 resistors
   standing, R3 and R11 side by side 2.2 mm apart, R13 at D16's end, R14
   between D19, D20, C15 and C16; C1 lying over R27.  Nothing to move;
   C1 is bent over R27 at assembly as on the original.
5. Streaks at max in BIRDS' colour picture: traced 2026-12-25 - the
   video's lost requests of `docs/timing.md`, hinging on D47 at its
   К555 maximum where the owner's board has КР1533ТМ2
   (`docs/findings.md`) - closed as a finding; whether the КР1533 of the
   owner's board go into the delays is the owner's (item 9).
6. Two drivers on the module's data lines after a read: traced
   2026-12-25 - D6 (К555АП6) turning back on `ДЧТ` while `-CAS` still
   holds the RAM's DO, the circuit's own (`docs/findings.md`) - closed.
7. The core on a DE10-Nano (plan 7e): whoever has one.
8. The module run's diskette and keys: made again from a clean checkout
   since 2026-12-25 - the diskette by `tools/games_disk.py --omega`,
   byte for byte the runs' (its test pins the SHA-256), the keys kept
   as `sim/board/ext-omega.keys` - closed.
9. The owner's to decide: whether `netlist/ext/copper.csv` (the photos'
   copper, not laid) stays; whether НС4's dangling 1991 copper is
   trimmed; whether the board takes the КР1533 delays of the owner's
   board at D47 (and D43, D15, D31) - fitted-1991.csv has only the 1991
   boards' readings.

## The walk of 2026-11-05..06, kept as history

The board run then was the owner's (`vvv104`, D70.15 on GND); Э3's board
was paused at stage 6b.  Its steps' sections and its open list follow.

**Walked 2026-11-05..06**, begun on commit a17d511 (trees: `rtl`
303e8f4, `firmware` 1a957b3 - neither changed by the walk); the emulator
`../ms0515` at 4325511.  What the walk found it fixed as it went, each in
a commit of its own; the corners and the tools' tests were run again on
the fixed tree.

| Step | State |
|---|---|
| 1. The netlist is consistent | pass, after a fix |
| 2. The netlist is the copper | pass: reproduces; Mick's last four differences read on Э3 |
| 3. The generated files are current | pass |
| 4. Chips and board, typical delays | pass, 73 of 73 |
| 5. The corners | pass, 73 of 73 at min and at max, after the tests were made to know a corner |
| 6. The real software on the board | ОСА and Omega to their prompts at typ, min and max: pass; on the core's drive too.  Found on the way and fixed: the controller's model ended a write a byte early and the bench's drive lost such writes; the boot runs made again on the fixed board, 17 of 17 pass.  Then games (BIRDS, Saboteur 2) found the КР580ВВ51А's model wrong twice about TxEN - a character written before TxEN went off was held, and one written with TxEN off never left the buffer - so that both stood still at their first instructions; fixed; the boots on the board so fixed, 17 of 17 pass; on it both games run at typ, min and max - BIRDS to its field with its sound, Saboteur 2 through its menu and briefing to the jump, the landing and its sound, by the keypad and by the joystick.  Saboteur 2 takes 20 s to load there, a block a turn of the diskette - open (9) |
| 7. The core | pass: built again after each of step 6's fixes, timing met, +0.630 ns at 120 MHz after the last |
| 8. The printed board | both boards placed on eight layers, as the 1991 board (owner, 2026-11-09), and checked against the netlist.  Four layers left 140 of 1258 connections, six 309; Э3's eight-layer routing from the empty board: 15 connections left, DRC 0 errors - open (item 5) |

## 1. The netlist is consistent

`python tools/netlist.py check`, `check vvv104`; `python -m unittest
discover -s tools/tests` with `$KICAD_CLI` set.

- **Found**: `netlist.py check` gave 14 errors, and had since 2026-10-21
  (eb8543f): that commit gave К555ИР16's pin 8 and КР1102АП15's pins their
  datasheets' names in `pinouts.csv` (`OC`; `W-S`, `1A`, `2A`, `1Y`, `2Y` -
  the board generator goes by `W-S`), while `nets.csv` keeps the labels
  Э3 draws (`OE`; `E`, `B`, `A`, `Y`, `YN`).  No net was wrong: the pin
  numbers agree.  It went unseen because no test ran the checker on the
  repository's own netlist.
- **Fixed** (0c7c524): `pinouts.csv` has a column `drawn` - Э3's label
  where it differs from the datasheet's name - and the checker takes
  either; two tests now run the checker on `netlist/` itself, as Э3 and
  as `vvv104`.
- **Result**: 0 errors both ways; 315 parts, 534 nets, 2129 pins on
  nets, 47 pinouts.  One warning, known: net `НАЧ H` has one pin
  (D97.12).  Tool tests: 112 of 112, none skipped.

## 2. The netlist is the copper

`tools/copper.py`, `footprints.py`, `mick_pdf.py`, `compare.py`,
`compare_mick.py`, `register.py`, `verify_traces.py` made again from
`$MS0515_DATA` (logs `build/step2-*.log`).  Their outputs are not kept in
the repository, so the check is their counts against `docs/findings.md`:

- copper: 3362 pads, 503 copper nets; footprints: 99 DIPs among the pads;
  the scans fitted to the traces at 2.0-2.1 px rms.
- `compare.py`: 1744 pins on pads, 0 placement problems; **8 joins** of
  the traces that Э3 keeps apart - the eight of the findings' table
  ("The copper against the schematic"), all closed there for Э3
  (2026-11-03); **171** schematic nets in pieces on the traces, as the
  findings say.
- `compare_mick.py`: 1331 signal pins in both readings, 1042 under the
  same name, **20 disagreements** - the findings' figures exactly.
- **Found**: four places of the 20 lines were written up nowhere in
  `docs/` (the findings said "settled so far"): `ЗАДЕРЖ L` (D83.26,
  D98.9), `ЗАП РЕГ H` (D79.3), `РВК1 H` (E3.1), `ЗЦ H` (D81.10).
- **Closed** (9c36306): each read on Э3 at full resolution - all four
  are as `nets.csv` has them; written into the findings with the crops
  in `docs/evidence/mick-differences`.  None of the 20 is open.

## 3. The generated files are current

`board.py check`, `ms7004_keys.py check`, `test_roms.py check`,
`kicad.py check`, `bom.py check`: all exit 0 - every generated file in
the repository is what its sources make.  `board.py` warns of four nets
nothing drives: `~D10.14`, `~D70.14`, `~D70.13`, `~D89.18`.

## 4. Chips and board, typical delays

`conan build . --build=missing -s compiler.cppstd=20`: 72 of 72 on
a17d511 (`build/baseline-typ.log`); with the walk's fixes and the one
test they added, `ctest --test-dir build/Release`: **73 of 73**
(`build/ctest-Release.log`).  The two tests of Э3's picture (`video:
Э3's board draws ...`) are marked may_fail and fail at typ (1 sample in
320 x 200, 1305 in 640 x 200), as stage 6b says.

## 5. The corners

`conan build . ... -o "&:corner=min"` / `max` on a17d511: 70 of 72 at
each (`build/baseline-min.log`, `build/baseline-max.log`).  None of the
failing tests had ever been run at a corner: the corners were last run
on 2026-11-01, the tests came on 2026-11-01..03.  Hence the rule in
`CLAUDE.md`: every corner when the board can change, a new test at every
corner on its first day.

- **min, `test_parts`: the two picture tests** - 4222 samples off the
  emulator's picture in 320 x 200, 100 in 640 x 200; Э3's board the same
  two numbers.  No change made it so: on the commit that brought the
  tests (421012f) they fail at min alike.  **Cause, measured**: the
  bench samples the picture at the rises of ТС15 H; the attributes'
  changes come 1 tick (min), 2 (typ), 3 (max) before the points', and at
  min the sampling tick falls between the two.  Single columns of
  samples at the edges and at every word's boundary; on a monitor, 8 to
  25 ns.  Not the board's fault (`docs/timing.md`, "Corners";
  `docs/evidence/corner-picture`).  **Fixed**: a board at a corner is
  held to the picture within one sample (`screen_compare.h`'s `slack`,
  with tests of its own); the typical board to the sample, as before.
- **min and max, `test_machine`**: its two comparisons set the core's
  machine (generated at the typical delays only) beside the bench's
  board at the corner - two different machines.  **Fixed**: the two are
  passed over at a corner, and say so.
- **max, `test_parts`, sound**: the node stood low with the way shut for
  4 ticks, the test allowing 3 - D93's delay (К555ЛА13: 19 ns typical, 2
  ticks; 30 ns at the most, 4).  **Fixed**: 4 at a corner.

With these, `ctest --test-dir build/min` and `build/max`: **73 of 73**
each (`build/ctest-min.log`, `build/ctest-max.log`).  Э3's two picture
tests (may_fail): at min both pass within one sample; at max 320 x 200
passes and 640 x 200 is 7 samples off - into the findings, the D70 case.

## 6. The real software on the board

`run_board 20000 FOLDER 30 disk=IMAGE keyboard [seed=N] [rom=...]`, 16
runs side by side, `build/baseline/boot/<run>/run.log` and frames.

- **A launch gone wrong, kept as a lesser result.**  The first nine runs
  were started without `keyboard`: ROM-B (and ROM-A) stopped at
  «Клавиатура не готова» and never read the disk
  (`build/baseline/<run>`).  What they do show, 20 s each: the ROM's
  self-test from random power-up states at typ (seeds 0-3) and max (1-3)
  with every fetch the emulator's; every frame compared the emulator's
  at max; at typ some frames 8 samples off at one place (400, 192: where
  the cursor stands - taken then for the cursor's blink out of step; it
  is not that, open list 3).
- **What a boot run checks.**  Up to the ROM's keyboard request the
  fetches are the emulator's; from there the emulator, given the ROM
  alone, goes another way (`fetch 1914937: the board at 173670, the
  emulator at 173640`; ОСА's at fetch 2685917) and the run is judged by
  its own lines.
- **ОСА** (`test_osa_games.dsk`, ROM-A), typ seeds 0, 1, 2, max, min:
  «ОСА Версия 1.0», `.SET TT QUIET`, the prompt, in 20 s - **pass**.
  Every DRAM read as written, but at max the cell 000:000 twice in the
  first 0.2 s (plan 7b's power-up cell - the bench's watch's own, not
  the board's: "Games" below).  Video requests lost: 0 or 1 at
  typ and min; 178 134 at max, the letters spoiled there (the design's
  margin, `docs/timing.md`).
- **Omega** (`test_vvv_system.dsk`), typ seeds 0-3, max 1-3, min 0-2:
  «ОМЕГА SJ(S) V05.04» and `.SET TT QUIET` in 20 s, every DRAM read as
  written; lost requests 0 or 1 at typ and min, about 80 800 at max.
  Its startup file's second line (`SET SL ON`) was not through: no
  prompt yet.
- **Omega to 30 s** (`build/baseline/boot30`, the same ten runs): the
  banner, `.SET TT QUIET` (at 17.5 s), the prompt (at 23 s) and from
  there only the cursor's blink - **pass** at typ, min and max.  It is
  the emulator's screen at its end: `ms0515-cli --no-config --rom
  ms0515-romb.rom --disk0-side0 IMAGE --frames 1500 --screenshot FILE`
  shows the same three lines, and the same at 1000 and at 2500 frames
  (compared by eye: the emulator is not followed past the ROM's keyboard
  request).  Every DRAM read as written in all ten; lost requests 0 or 1
  of 28 125 001 at typ and min, some 246 450 at max, the letters spoiled
  there as ОСА's.  Not shown: that `SET SL ON` took effect - the line is
  not echoed after `SET TT QUIET`, and only a key typed would tell.
- **The core's drive** (`drive=logic`, Omega, typ): 2420 blocks read, 4
  written, the two images the same at the end - plan 7c's figures.  The
  two drives' lines differed in 7322 stretches, the longest 120 ticks,
  the first at 0 s; `docs/bench.md` said "only while a track is loaded
  after a step, some thousand ticks each".  The description was wrong,
  not the count: while the logic loads a track the bench's drive gives
  its flux pulses and the logic none, so a stretch is one pulse (120
  ticks) and a load a run of them - `docs/bench.md` and
  `logic_drive.h` now say so.
- **The core's drive against the bench's, to 30 s**
  (`build/baseline/logic`, `boot30/omega-typ-logic-drive`): Omega
  reaches its prompt as on the bench's drive (its kept frames change
  where and when that run's do), 2740 blocks read, 8 written - and **the
  two drives' images differed at the end**, where at 20 s, 4 blocks
  written, they were the same; and 42 ticks of their lines differed
  later than 3 ms after a head's move, where the design has none.
- **Found** with two runs printing every write (`build/baseline/logic2`,
  `logic3`; the printing not in the tree) and `test_mc5305`.  Two faults,
  neither the core's drive's:
  - *The controller's model* (`rtl/chips/kr1818vg93.sv`) let WG fall as
    the FF byte after a sector's CRC began, not as it ended: the gate on
    for 530 bytes (measured on the board: 2 035 321 ticks) where the
    datasheet's sequence, which `docs/vg93.md` gives, is 531.
  - *The bench's drive* (`sim/board/drive.h`) made the cells it reads a
    write by from ДЗП's falls alone, so the cells after the last fall
    never came: with nothing written after the CRC, a field whose CRC
    ends in a 0 was never whole and **the write was lost**.  The logic's
    drive counts cells by time and took it.
  On the board: the writes at 14.704 and 14.743 s (blocks 143, 145)
  change nothing in either image; those at 18.202 and 18.422 s (168,
  159) both drives take; those at 21.802 and 22.022 s (168, 159 again)
  the logic's takes and the bench's does not - two bytes apart in each.
  The 42 ticks are 21 after each of the writes at 18.2 and 18.4 s: the
  first cell after the CRC is a clock cell that depends on the CRC's
  last bit, the bench's drive had the new sector there at once and the
  logic the old one still, and the gate went off 99 ticks into that
  120-tick pulse.
- **Fixed**: the controller's model holds WG for the FF byte (a test of
  the gate's length, 531 bytes); the bench's drive counts the cells
  after the last fall up to the write's end (a test of a field with
  nothing after its CRC, its last bit 0 or 1; and the two drives beside
  each other on such a field in `test_mc5305`).  `test_mc5305` also
  writes each of a track's ten sectors by its place in every layout on a
  single-sided image, four sectors one after another in a turn, a sector
  before its place, and compares the lines while a sector is written.
  The run's report now counts the ticks within four bytes after a
  write's end apart, and lists the blocks where the images differ.
  `ctest` at typ, min and max after the fix: **73 of 73** each
  (`build/ctest-Release.log`, `ctest-min.log`, `ctest-max.log`).
- **What it means for the runs above.**  Every boot run of this walk was
  made with the controller's model a byte short and, but for the two
  `drive=logic` ones, on the bench's drive that lost such writes: the
  system's later writes of its own disk did not reach the image.  They
  reached their prompts all the same (the blocks were not read again
  within the runs), but the runs are of the board before the fix.
- **Run again after it** (`build/baseline/after/<run>`, 2026-11-06
  08:30 to 12:25, the tree of 26b39da, 17 runs side by side;
  `build/baseline-after.log`, `baseline-after-seeds.log`) - **pass**,
  all seventeen:
  - *ОСА, 20 s*: typ seeds 0, 1, 2, min, max (seed 1), and typ on the
    core's drive - «ОСА Версия 1.0», `.SET TT QUIET`, the prompt in all
    six; every DRAM read as written (`0 differ`); lost requests 0 or 1
    at typ and min, 178 210 at max, the letters spoiled there as before.
    The typ and min runs end on the very fetch counts of the runs before
    the fix: ОСА writes nothing in its 20 s (`0 written`).
  - *Omega, 30 s*: typ seeds 0-3, min 0-2, max 1-3, and typ on the
    core's drive - the banner, `.SET TT QUIET`, the prompt in all
    eleven; every DRAM read as written; lost requests 0 or 1 at typ and
    min; 246 382, 246 462 and 246 417 at max, the letters spoiled there.
    The fetch counts are a few off the runs' before the fix (min, seed
    0: 11 658 515, was 11 658 506) - a write a byte longer.
  - *The core's drive beside the bench's* (`omega-typ-logic-drive`):
    2740 blocks read, 8 written, **the two images the same**; 0 ticks
    of their lines apart within four bytes after a write's end, 0 later
    than 3 ms after a head's move - the lines differ only while a track
    loads (8368 stretches, none longer than a pulse, 120 ticks).
    Neither image differs from the one mounted, and that is what a
    drive that took all eight writes ends
    with: the system's later writes put back what its earlier ones
    changed (the run before the fix that printed every write,
    `build/baseline/logic3`: after them the logic's blocks 159 and 168
    as mounted, the bench's 3 and 2 bytes off).  Its kept frames change
    at the frames the bench drive's run's do, and the last ones are the
    same sample for sample.  ОСА's (`osa-typ-logic-drive`): 1330 blocks
    read, none written, the images the same, no tick apart late.
  - `omega-typ` left a snapshot of the machine at the prompt
    (`build/baseline/after/omega-typ-24s.snap`, at 24 s).
- **Games** (the owner's word, 2026-11-06: a harder test than a boot -
  BIRDS, which sounds at once, and the 1991 Saboteur 2, which works
  through the memory dispatcher's banks and reads the joystick).  The
  bench was given the speaker's node as `sound.wav` and the joystick
  (`joy=FILE`), and a diskette is made for it - DEC RT-11 SJ with the two
  games (`tools/games_disk.py`; `docs/bench.md`, "Games"; 6716c7b).
  - *The diskette booted* at typ, min and max (`build/games/boot-<corner>`,
    24 s, the tree of 6716c7b): «RT-11SJ V05.04», `.SET TT QUIET`, the
    prompt at 13.5 s in all three.  The speaker's node gives the ROM's
    self-test's five notes - 331.1, 417.3, 496.2, 662.3 and 331.1 Hz,
    0.35 s each, from 2.94 s (typ) - the same in the three corners.
    Every DRAM read
    as written at typ and min.  At max 900 reads of the cell 000:000
    differ (000000 read, 177605 written) - the bench's watch's own, not
    the board's (the next item).  Lost requests: 0 at typ and min,
    337 952 at max.
  - *The cell 000:000 at max: the watch's shadow was the one off.*  The
    watch (`sim/board/dram_watch.h`) had no time in its lines; given
    one (each read that differs with its time, whose it is and when the
    cell was written; the first and the last kept), the max corner's
    first 0.4 s (`build/cell0/short`) says: the "write" of 177605 is at
    0.000000 s, all 900 reads are the processor's, none the video's,
    the first at 0.000374 s, the last at 0.207377 s - a microsecond
    before ROM-B's test first writes the cell (0.207378 s).  From an
    unseeded power-up at max -RAS, -CAS and both -WE stand low at the
    first tick with 177605 on МК; the watch began with its "strobes
    before" high and took that for a falling edge and a write.  No
    КР565РУ5 does: the chips' own "before" start low (the cell reads
    000000).  The reads are the processor's of address 0 before the
    board's reset has started it at the ROM (fetches at 000000 and
    140004 from 24.3 ms, `build/cell0/f`; the first fetch counted comes
    between 60 and 70 ms) and its test's; with ROM-A the cell is read
    twice in that time, hence ОСА's two.  Fixed in the
    bench: strobes that stand low at the watch's first tick are no
    edges (`test_dram_watch`, seen failing with the very line of the
    run).  The same 0.4 s after it: 0 differ, one write and 900 checked
    reads fewer (`build/cell0/short-fixed`).  The board is not touched.
  - *Found: the model of КР580ВВ51А held a character.*  `R BIRDS` and
    `R SABOT2` typed at the prompt from the snapshot at 14 s (`keys=`,
    `build/games/birds-<corner>`, `sabot-load-<corner>`): both load;
    Saboteur 2's title picture stands from 16.5 s in the three corners
    (max's the very samples of typ's); then neither game goes on.
    BIRDS sits at 001012 from 16.55 s (`irq`, `build/games/birds-diag`):
    its first instructions wait for TxRDY in the keyboard USART's status
    (`BIT #1,@#177442`), send the keyboard 231 twice and take TxEN off
    (command 064); Saboteur 2's `SABOT2.DAT` begins with the same lines.
    TxRDY never came, because ROM-B had left a character in D22's
    buffer: at 4.8158 s it writes the command 007, the data 021, the
    data 220 and, 10 µs after it, the command 006 - TxEN off with 220
    still in the buffer (`watch=0177440-0177463`,
    `build/games/kbd-diag-a`; the keyboard heard 021 and no 220).  The
    same at 2.78 s, where the 220 left only at 4.808 s, when TxEN came
    back.  The 8251A sends what was written before a Tx Disable
    (`docs/vv51.md` §7, DS p.2-2, p.2-4 - written down there and not
    done by the model, which began a character only with TxEN on).  The
    emulator's USART is always ready, so both games run there.
  - *Fixed*: `rtl/chips/kr580vv51.sv` - a character that waited in the
    buffer while the transmitter was on is still sent after TxEN or
    -CTS goes off; one written with it off waits.  Test first: two cases
    of `test_kr580vv51` (TxEN, -CTS), seen failing.  `ctest` at typ, min
    and max after it: **75 of 75** each (the two bench tests of 6716c7b
    added to the 73).  On the fixed board the keyboard hears 247, 021,
    220 one after another at 2.78 s, and 253, 021, 220 at 4.81 s
    (`build/games2/boot-<corner>`, fa63fda's tree, to 16 s: the prompt
    in the three corners).
  - *The same chip, a second time.*  On the board so fixed the games
    still stood (`build/games2/birds-<corner>`, `sabot-load-<corner>`):
    BIRDS writes its first 231 at 16.550372 s and stands at 001030, its
    second wait for TxRDY (`build/games2/birds-diag`).  ROM-B turns TxEN
    on only around its own writes and leaves the command at 006, TxEN
    off; the character written then never left the buffer.  And 006 is
    what a program finds under Omega too (the emulator's states at the
    prompts: Omega and DEC RT-11 on ROM-B 006, ОСА on ROM-A 047) - the
    system the games were written under, so on the machine TxRDY comes
    back after a write with TxEN off.  The datasheet does not say what
    becomes of such a character.  Chosen: it leaves the buffer for the
    shift register as soon as that is free and begins there when TxEN
    comes on; TxEMPTY stays high meanwhile (`docs/vv51.md` §7; what is
    left open is §13, 13: kept, dropped or sent at once - only if sent
    at once does the keyboard hear the games' 231, "no key click",
    while the game runs; asked of the owner).  Test first: a case of
    `test_kr580vv51`, seen failing.
    `ctest` at typ, min and max after it: **76 of 76** each (with
    `test_dram_watch`).
  - *What it means for the runs above.*  Every boot run of this walk
    was made with the keyboard's commands late or lost - nothing in the
    bench's keyboard stub acts on them, but the processor's path is not
    the same: the fetch counts of the games diskette's boot before and
    after the fix part at 2.79 s by a fetch or three
    (`build/games/boot-typ`, `build/games2/boot-typ`).  In the MiSTer
    core the МС 7004's own model was the one not hearing them.  So the
    seventeen boots were made once more, on the board after both
    fixes (`build/baseline/after3`; those begun after the first,
    `after2`, were stopped), with the diskette's boot and the games
    (`build/games3`).
  - *The seventeen boots on the board after both fixes*
    (`build/baseline/after3/<run>`, 2026-11-06 17:44 to 21:08, the tree
    of 127a404; `build/baseline-after3.log`,
    `baseline-after3-seeds.log`) - **pass**, all seventeen, the runs of
    "Run again after it" above one for one: the banners, `.SET TT
    QUIET` and the prompt in each (`build/baseline/after3/last.png`,
    the last kept frame of each; the letters spoiled at max as before);
    every DRAM read as written (`0 differ`, at max too - the watch's
    start is mended); lost requests 0 or 1 at typ and min, at max
    178 210 (ОСА) and 246 366, 246 467, 246 420 (Omega).  The keyboard
    hears ROM's commands whole in every run: 247, 021, 220 at 2.75 to
    2.80 s, and 253, 021, 220 at 4.78 to 4.82 s under ROM-B, at 6.64 to
    6.68 s under ROM-A.  ОСА's six runs end on the very fetch counts of
    the runs before the USART's fixes, and their last frames are the
    same file for file: ROM-A never waits for the transmitter.  Omega's
    eleven are 140 to 200 fetches short of theirs (typ, seed 0:
    11 633 813, was 11 633 968); the last frames of the five at typ are
    the same, those at min and max not sample for sample.  The core's
    drive beside the bench's as before: Omega 2740 blocks read, 8
    written, ОСА 1330 read, none written, the two images the same and
    as mounted.
  - *The games diskette's boot on that board* (`build/games3/boot-<corner>`,
    15 s): the prompt in the three corners
    (`build/games3/view/boot840.png`), the five notes at the times
    above within 0.1 ms, every DRAM read as written in all three, lost
    requests 0, 0 and 126 714.
  - *BIRDS on it* - **runs**, typ, min and max (`build/games3/birds-<corner>`
    14 to 23 s, `birds2-` to 30 s, `birds3-` to 35 s, each from the
    snapshot the one before left).  `R BIRDS` typed from 14.2 s, Return
    at 14.62 s.  The screen fills with coloured squares by 16.97 s and
    they thin out (`build/games3/view/first.png`, `birds.png`); the
    title - «FIREBIRD», «1990 LWOW SOFT», the scores, «PRESS ANY KEY TO
    START» - stands at 25.46 s at typ and min and by 26.46 s at max
    (`birds2.png`); Space at 27.5 s brings the curtain of coloured bars,
    and from 31 s the field: the line of the score, the lives and
    «WAVE01», a flock that flies and drops, the ship, a hit's white
    flash, the lives going from three to two (`birds3.png`; the
    emulator's field: the same line and sprites).  The flocks are not
    the same in the three corners: the game's chances follow its timing.
    Sound from 16.6306 s (typ and min; 16.6373 s at max): 43 065, 43 602
    and 43 605 edges of the speaker's node to 23 s, the commonest gap
    between them 90 us in all three, none while the title stands, then
    again from the key (`birds*-<corner>/sound.wav`; the bench's "tones"
    are stretches of evenly spaced edges, and a noise has few).  Every
    DRAM read as written in the nine runs; lost requests at max 294 886,
    272 599 and 57 436, and their marks in max's frames as in the boots.
  - *Saboteur 2 on it* - **runs**, typ, min and max, and **loads
    slowly**.  `R SABOT2` typed from 14.2 s, Return at 14.68 s
    (`build/games3/sabot-load-<corner>` to 25 s, `sabot-load2-` to 40 s).
    The title picture stands from 16.47 s; the diskette is read until
    36.83 s (typ and min; 37.23 s at max); the picture of the menu comes
    at 39.43 s and the menu - K KEYBOARD, P PROTEK, J KEMPSTON, R
    REDEFINE KEYS, M ALTER MISSION, S START GAME - by 39.93 s (max half
    a second later; `build/games3/view/sabot-load2.png`).  No sound, and
    every DRAM read as written.  Then from the snapshot at 40 s, twice:
    - *the keypad* (`sabot-kbd-<corner>`, to 53.5 s): Space 40.8 s, S
      41.6 s - the yellow «MISSION BRIEFING ... PRESS ANY KEY TO
      CONTINUE»; Space 43.2 s - the game: the moon, the hang-glider
      flying in, the panel (PAY, the strength, TIMER 998, SHURIKEN
      HELD, NOTHING NEAR); keypad 5 at 46.1 s - the figure lets go and
      falls from screen to screen, lands crouching on the girder at 50.2 s
      (50.4 s at max) and stands, the strength shorter; keypad 4 at
      51.7 s turns it left (`build/games3/view/sabot-kbd.png`,
      `sabot-kbd-figure.png`).  The game's first sound is the landing's,
      as the owner said: 200 edges, 50.229 to 50.339 s at typ, 50.212 to
      50.301 s at min, 50.386 to 50.477 s at max.
    - *the joystick* (`sabot-joy-<corner>`, to 55 s; J at 41.6 s, S,
      Space at 44.0 s): fire held from 46.9 s is the jump, the landing's
      sound from 51.03 s (51.01 s min, 51.18 s max); then right, left,
      down and up held in turn from 51.5 s, and the figure runs right,
      runs back left, crouches, leaps (`build/games3/view/sabot-joy.png`,
      `sabot-joy-figure.png`);
      260, 260 and 240 edges of sound to 53.4 s.  The cell watched
      (`watch=041460-041461`) takes 020 at 47.0006 s, 001 eight times
      from 51.579 s, 002 nine times from 52.535 s, 004 three times from
      53.573 s and 010 at 54.043 s (typ) - the lines held, each within a
      tenth of a second of its being set.  It is not a variable of the game's, as
      `docs/bench.md` had it: the game draws its control bytes into a
      column of screen cells through the video window (`SABOT2.DAT`
      004354 on), and 041460 there is where the third lands, 041461 its
      attribute.  During the fall the same cell takes other values (typ
      0120, 0370, 0170; max 001, 007, 0100) with no line held - the
      game's own: what it reads off the port (001464: `MOV @#177542,R0`,
      `COM`, `BIC #177740`) has five bits.
    Every DRAM read as written in the twelve runs; lost requests at max
    67 505 and 194 969 (the loading), 323 934 and 348 383.
  - *Why it loads for 20 s.*  The loader reads `SABOT2.DAT` (85 blocks)
    a block a request and works on each for 23 ms (6400 of its 7700
    fetches between two requests are its own and ROM-B's: 4608 at
    0021xx, 1792 at 1670xx).  The handler
    (the diskette's `DZ.SYS`, the DEC kit's; taken apart from the
    emulator's state at the prompt, 153520 on) begins every request with
    Read Address (command 300), sets the track and the sector and gives
    Read Sector (200) - `watch=0177600-0177677`, `build/games3/sabot-fdc`:
    300 at 17.013447 s, 200 at 17.032040 s, the 512 bytes taken from
    17.232940 to 17.249294 s, the next 300 at 17.272391 s, the sectors 8,
    10, 2, 4 of track 19.  The blocks lie two sectors apart (the
    driver's 2:1 interleave), the next one's ID some 21 ms after the
    last one's end; by the time Read Address has read an ID and Read Sector
    is given, it has passed, and the block costs a turn: **240 ms a
    block**, 85 of them 20.4 s.  Nothing stands still: the processor
    waits in the handler's loop for DRQ (153574) between them.  Omega's
    own `DZ.SYS` begins a request the same way (from the emulator's
    state at Omega's prompt: 153054 `JSR R0,153626` with 300 in line,
    then 153134 `MOVB @#177644,@#177642`).  The emulator shows the menu
    7 to 8 s after Return: its controller finds any sector 5 ms after
    the command (`TYPE2_SEARCH_CYCLES` of its `floppy.c`), with no
    turning diskette under it.  Which the machine did is not in the
    files; the same game from Omega's own diskette, run on the board
    and its block's cycle taken apart (open list, 9), shows the 20 s to
    be the game's and the diskette's, not the model's.
  - *The bench's line after a snapshot*, "the keyboard heard 220" at the
    load's time, is the bench's: its count of codes heard starts at zero
    and the stub's list comes with the snapshot.  The games' own 231s
    were not heard in these runs - the model then held a character
    written with TxEN off; since the owner's answer (open list, 8) it
    sends it, and the stub hears them in `test_kr580vv51`'s terms
    (`docs/vv51.md` §7); the games' runs were not made again.

## 7. The core

`quartus_sh -t boards/de10nano/core.tcl`, reports in
`build/mister/output_files/`.  Built twice: on a17d511
(`build/baseline-core.log`), and again on 26b39da
(`build/baseline-core2.log`, 2026-11-06, 20 minutes) after step 6
changed `rtl/chips/kr1818vg93.sv` (a state more in the write's
sequence).  The figures are the second build's, the first's in
brackets.  A third build (`build/baseline-core3.log`, 2026-11-06 15:39
to 16:05) after step 6 changed `rtl/chips/kr580vv51.sv` (the character
owed): 13 983 ALMs (33 %), the memory, RAM and DSP blocks as before;
every domain met; the 120 MHz domain's setup slack +0.633 ns, Fmax
129.87 MHz, hold +0.374 ns; the least setup slack of all +0.387 ns
(HDMI's PLL), the least hold +0.220 ns (the same).  A fourth
(`build/baseline-core4.log`, 2026-11-06 18:09 to 18:38) after the same
chip's second change (the character held in the shifter): 13 850 ALMs
(33 %), 17 760 registers, the memory, RAM and DSP blocks as before;
every domain met; the 120 MHz domain's setup slack +0.630 ns, Fmax
129.82 MHz, hold +0.364 ns; the least setup slack of all +0.304 ns
(HDMI's PLL), the least hold +0.208 ns (the same).  A fifth
(`build/baseline-core5.log`, 2026-11-08 16:03 to 16:28) on the 50 Hz
board (item 12) with the ВВ51 sending under TxEN off (item 8): 13 754
ALMs (33 %), the memory as before; every domain met; the 120 MHz
domain's setup slack +0.734 ns, hold +0.350 ns; the least setup slack
of all +0.483 ns (HDMI's PLL), the least hold +0.241 ns (the same).
The `.rbf` in `build/mister/output_files/` is this build's - the one
for plan 7e's first hour on a DE10-Nano.

- Resources (`ms0515.fit.summary`): 13 557 of 41 910 ALMs, 32 %
  (13 963, 33 %); 1 643 857 of 5 662 720 block memory bits (29 %), 214
  of 553 RAM blocks, 33 of 112 DSP blocks (29 %) - as before.
- Timing (`ms0515.sta.rpt`, the template's single model): every domain
  met.  The 120 MHz domain (`emu|pll ... general[0]`): setup slack
  +0.239 ns, Fmax 123.55 MHz, hold +0.344 ns (+0.647 ns, 130.11 MHz,
  +0.350 ns).  It is now the least setup slack of all (before: +0.469
  ns, HDMI's PLL).  The change is one state in one chip, and the 0.4 ns
  between the two builds is not its path: the fifteen worst paths of
  the second build (`report_timing`, `build/mister/worst.txt`) are the
  key translator's (`ms7004_keys`: `ev_q` and the 8035's port to
  `found`, +0.239 and +0.291 ns) and the drive's writer's (`layout_q`
  to `there`, from +0.407 ns), none in the controller.  The fitter
  placed the design anew; its margin at 120 MHz is a few tenths of a
  nanosecond either way, as plan 7d's history shows.
- Not done: the post-fit netlist on the bench (plan 7d).

## 8. The printed board

The owner's board first (`docs/plan.md` 8d).

- `tools/pcb.py vvv104`: 312 footprints, 536 nets,
  `kicad/ns4-vvv104.kicad_pcb` - placed, no wires.  `pcb.py check
  vvv104`: 0 differences from the netlist; `pcb.py check` (Э3's board,
  placed the same way): 0.  The two boards' placements compared part by
  part: none differs.
- The placed board through KiCad's DRC before any wire (`kicad-cli pcb
  drc --severity-all`, `build/drc/vvv104-placed.json`): no error; 59
  warnings, all the silkscreen's (55 overlaps, 2 clipped by the board's
  edge at XS2, 2 over copper); 499 unconnected items, there being no
  wires.  So the placement brings no clearance or courtyard fault into
  the routing.
- `tools/route.py vvv104 start`, `run 2 5`: from the empty board, 1258
  connections; unrouted after each chunk: 382, 238, 162, 116, 81, 64, 50
  (2026-11-06 06:30), 25, 20, 18, 16, 14, 11, 9, 8 (10:08), 0 violations
  by Freerouting's count throughout (`build/route-vvv104/progress.txt`).
  It **stopped at 8**: five chunks of 2 passes and then three of 12
  (`run 12 3`) gained nothing.  The eight: `Д15 H`, `ДЧТ L`, `ТС4 H`,
  `Д05 H`, `МК02 H`, `МК07 H`, `~VT1.C2`, `Р15 H`, one connection each.
- **Found when that state was put on the board** (`route.py vvv104
  finish`; the board kept as
  `build/route-vvv104/ns4-vvv104-routed8.kicad_pcb`, KiCad's DRC of it
  `build/drc/vvv104-routed8.json`; the tracked board put back as placed,
  nothing of the routing committed).  `pcb.py check vvv104`: 0
  differences from the netlist - the wires join the right pins.  But it
  is not the board `docs/plan.md` 8 describes (signals outside, ground
  and +5 V as planes inside):
  - *The signals run over the plane layers.*  Track on In1.Cu 25.2 m
    (5396 segments), on In2.Cu 30.3 m (5274), on F.Cu 11.5 m (2506), on
    B.Cu 12.0 m (3005).  The planes are cut to pieces by it: 242 `GND`
    and 181 `+5V` items unconnected, 114 thermal reliefs starved.
    Cause: the design handed to Freerouting (`build/route-vvv104/ns4.dsn`)
    names all four layers `(type signal)` - `tools/pcb.py` draws the
    planes as zones and leaves the layers' type as it was; Freerouting
    logs that it takes the planes' nets as routed by the plane, and
    routes signals through the same layers.  Its "0 violations" is by
    that design.
  - *Tracks narrower than the rule.*  3740 segments 0.1874 mm wide, 50
    of 0.15 and 33 of 0.125, where the rule given is 0.25 mm and the
    board's least 0.2 (DRC: 199 `track_width` errors).  Where the widths
    come from - not looked into.
  - *The edge.*  40 `copper_edge_clearance` errors, 0.35 to 0.47 mm
    where 0.5 is set.
  - *It was so from the first routing*: the board routed on 2026-11-04
    (f83c375's `kicad/ns4.kicad_pcb`) has 22.7 m of track on In1.Cu and
    28.0 m on In2.Cu, and the same narrow widths.  No routed board had
    been through KiCad's DRC in this walk until now; the placed one had.
- **A probe of the planned stack** (`build/route-probe2`, nothing
  tracked): the same empty design with In1.Cu and In2.Cu named `(type
  power)`, so that no signal may use them, 12 passes.  Its first pass
  left 592 of 1258 unrouted (the four-layer routing's first pass: 528).
  It ended on 2026-11-06 at 21:32, 9.8 hours in all
  (`build/route-probe2/freerouting.log`): unrouted after each pass 592,
  431, 326, 264, 221, 194, 176, 156, 177, 162, 140, 140, no violation
  by Freerouting's count.  So with this placement and these rules the
  two outer layers did not take the board in 12 passes - **140 of 1258
  left** (the four-layer routing had 64 left after its twelfth), and
  the last five passes moved between 177 and 140, the twelfth gaining
  nothing.  More passes were not tried.
- Not done, and not to be done on this routing: DRC to no errors, Э3's
  board from this one.  What the board's stack is to be is the owner's
  to say, the probe having ended (open list, 5).

## Open after the walk of 2026-11-05..06

1. Omega's startup to its end (step 6) - done, pass.  A command typed
   at the prompt (`keys=FILE`, the МС 7004's codes by the key's place):
   tried on 2026-11-07 with `R SABOT2` at 24.2 s on the games diskette
   made from the owner's system (`build/games-omega`, the min corner to
   33 s) - **nothing is echoed**, and the `irq` log shows why: the key's
   bits reach D22's RxD, but the request `ЗАПР КЛ` never rises, where
   under the dec kit's diskette it rises 2 ms after the key.  D22's
   receiver stays idle because its clock is gone: D9's counter 0 holds
   1, not the ROM's 26 (seen inside the model, a bench print made for
   the look and taken out again).  The writer, found in the emulator and
   then seen on the board at 10.417 s of its boot from power-on
   (`build/games-omega/boot-d9`, the same print: the fetches at 005214,
   005222, 005226 and counter 0's reload going from 26 to 1): the
   installation check of EX.SYS, the electronic disk's handler on
   that diskette, which Omega's bootstrap runs at boot - `MOV #177530,R5;
   MOV #210,6(R5); MOV #1,(R5); CLR 2(R5)`, the module's ВВ55 at
   177530-177536 (ms0515-devel's `handlers/ex/EX.MAC`).  On Э3 as drawn
   D80 decodes `АД05`-`АД07` alone, so these are D9's registers too:
   counter 2 latched, counter 0 set to 1, counter 1 to 0 - and with N =
   1 in mode 3 the model's output is low 32 768 clocks of every 32 769, no baud
   clock for the keyboard.  The owner's machine had the wire from `АД03`
   to D80.5 (`docs/findings.md`, "The green wire"), which keeps these
   addresses off the board's own chips: there the same boot left the
   keyboard alive, as it must have.  The emulator decodes the timer at
   177520-526 only, and its ВВ51 has no clock to lose, so it cannot show
   this.  Not the model's error - the board as drawn, with a system
   diskette made for the machine with the module.  Run again with EX.SYS
   taken off the diskette (`build/games-omega2`, begun 2026-11-07 02:05,
   three corners, `R SABOT2` at 24.2 s, to 52 s): **the keyboard lives**
   - at min the nine keys are echoed as typed and the Enter taken, the
   cursor on the next line at 26.5 s (`build/games-omega2/min26.png`,
   the prompt at 24 s beside it), and the game's title at 28.5 s on all
   three corners - a program loaded from Omega's disk, and item 9 has
   its second handler (the same 20 s under it).  Whether `SET SL ON`
   took effect the screen cannot say: `SET TT QUIET` before it stops
   the command file's echo, and the prompt shows `.SET TT QUIET` alone;
   a look into a snapshot is left.
2. The core's drive against the bench's (step 6): found and fixed -
   the controller's model ended a sector's write a byte early and the
   bench's drive then lost the write; the core's drive was right.  The
   core is built again (step 7), the boot runs made again on the fixed
   board: 17 of 17 pass, the two drives' images the same after Omega's
   eight writes.  Closed.
3. The cursor's 8 samples in the self-test's frames at typ (step 6) -
   looked into on 2026-11-07 (`build/cursor`: the run without a keyboard
   made again to 5.6 s, a frame's nets tick by tick with `edges=`, half
   a second with every frame kept).  Not the blink's phase.  The words
   of «Клавиатура не готова» flash (attribute F2), and so do the two
   lines of the cursor after it (B8); the six lines above the cursor
   are plain (38).  In the half of the flash where the message stands
   inverted, the plain word after it shows its ink for 3 master ticks
   (25 ns) before its paper: the attribute registers change at tick
   660813570, the output goes from the message's red to black at 572
   and to grey at 575.  The colours go from the registers to the
   inputs of the multiplexers D63, D69; their selection ВК8 H comes from
   D55's БЛНК through D31 (with ТМ H and РАЗР L) and D39's XOR with the
   point ДПСЛ H - two gates later.  ТС15 H rises
   at 574, inside it, and the bench takes its sample there: one black
   sample at the word's start on six lines, and one after the cursor's
   bar on its two - the 8; on the earlier screens the 2 after the
   cursor's bar alone.  The emulator's picture has no such stretch, and
   the compare lets a flashing word be in either phase, so only the
   plain words next to one are counted.  On a monitor it is 25 ns of
   the next word's ink at the edge of an inverted field - a fifth of a
   320 x 200 point; at the corners the compare's one sample of slack
   takes it.  It is the board's, at the typical delays of К555ЛА4 and
   К555ЛП5, of a kind with the attributes coming 17 ns before the
   points (`docs/timing.md`, "Corners").  Nothing changed.  Closed.
   Seen on the way: the flash turns every 8 frames, 16 frames a cycle
   (`build/cursor/f`: frames 336, 344, 352, 360) - ТМ H is D59's count
   of the frame sync by 16: 3.76 Hz at the 60.1 frames a second the
   board then ran, 3.1 Hz at the 50 it runs since 2026-11-08.  The kept
   frames, every 30th, showed it as 120 frames a phase.  The emulator
   turned its flash every 30 frames; since its v1.21.0 every 8, as here.
   The compare takes either phase, so no run here depends on it - and
   since the 50 Hz page it knows the one sample a plain word shows its
   ink before its paper after an inverted flashing one
   (`sim/board/screen_compare.h`): the frame the picture tests take now
   falls in that half.
4. The post-fit netlist on the bench (step 7, plan 7d).  Tried on
   2026-11-06 in the build tree (`build/postfit`, nothing of it in the
   repository), and it does not work as tried:
   - the machine alone (`rtl/ms0515.sv`, no `sys/`) goes through Quartus
     - 6 021 ALMs, 1 259 600 block memory bits, no DSP block - and the
     EDA netlist writer gives its post-fit netlist as Verilog: 9 912
     `cyclonev_lcell_comb`, 5 237 `dffeas`, 158 `cyclonev_ram_block`, the
     pins' buffers and one `cyclonev_clkena`;
   - Quartus's simulation models are open for those cells but the last
     (`quartus/eda/sim_lib`: `cyclonev_atoms.v`, `altera_primitives.v`,
     `altera_lnsim.sv`); the clock's enable cell, encrypted, needs a
     stand-in of two lines;
   - Verilator 5.044 stops on the netlist with an internal error
     (`V3Gate.cpp:962`) unless its gate optimisation is off (`-fno-gate`),
     and wants `--no-timing` for the models' delays;
   - so built, beside the RTL machine with the same inputs, the model
     runs some 80 master ticks a second and its outputs differ from the
     RTL's at every tick from the first (`ce_pix` stuck high, `kbd_tx`,
     `kbd_bell`, `speaker`): Quartus's models do not work without their
     delays, not a finding about the fit.
   What it would take: models of our own for the three cells (the
   flip-flop, the look-up table, the RAM block), which Verilator can
   optimise.  The owner left the decision here (2026-11-07), and it is
   **not to make them**: three cell models of our own would test the
   fitter's netlist against our idea of the fitter's cells, be redone
   at every change of Quartus, and say nothing the timing analysis
   (`ms0515.sta.rpt`, the slack at 120 MHz at the slow and fast
   corners) does not; the fit is trusted as every MiSTer core trusts
   it, and 7e - a board - is its check.  Closed.
5. The printed board (step 8): the routing as made is not the board
   planned - Freerouting was given the plane layers as signal layers
   and ran more than half the track over them; it also left 8
   connections, narrow tracks and the edge's clearance.  First
   `tools/pcb.py` has to hand the inner layers over as planes.  The
   probe of that (step 8) left 140 of 1258 connections on the two outer
   layers after 12 passes, so the stack is the owner's to choose: two
   more signal layers, other rules (track and clearance), another
   placement, or more passes.  After that: DRC, the silkscreen's
   warnings, Э3's board from it.  The owner's word (2026-11-07): go on
   with it when the processor is idle, and so that it is not made
   twice - the owner's board's netlist is settled (6b is Э3's board's
   question; item 8 is a chip's model, not a connection), so the
   routing is of the board as it is.  **Begun the same day** (commits
   794847d to 576353d, `docs/plan.md` 8): the stack is **six layers** -
   F, In1, In4, B for the signals, In2 the ground plane, In3 the +5 V
   plane, typed `power` so that KiCad's export says so (Freerouting
   keeps off a layer only when it is power-typed *and* carries a
   plane - seen on a 20 x 20 mm test board); two signal layers left
   140 connections, four took the whole board but 8.  The narrow
   tracks were Freerouting's automatic neckdown (3/4, 3/5, 1/2 of the
   width when a connection does not fit - exactly 0.1874, 0.15 and
   0.125 mm), now off; the edge was Freerouting's own 0.25 mm copper-
   to-edge default, now given KiCad's 0.5.  Found on the way: the
   placement was not reproducible - a set of pins iterated in Python's
   per-process hash order moved 14 to 31 small parts between builds;
   sorted, two builds are now identical.  The probe (`build/route-six`,
   one pass): 486 of 1258 left (four layers' first pass 528, two
   signal layers' 592), no track on In2/In3, every width 0.25 or 0.6,
   KiCad's DRC **0 errors** (`build/drc/vvv104-six-probe1.json`; the
   61 warnings are the silkscreen's and one stub).  The full routing
   ran on from that state (`build/route-six/progress.txt`): 1-pass
   chunks stall - each Freerouting run begins its ripup escalation
   anew, 17 chunks took 486 to 335 - and 8-pass chunks (`run 8 2`,
   from 16:30) gave 335, 318, 309 and 302 inside the next, some five
   connections an hour and slowing (DRC at 335: 0 errors, the 335
   spread over the whole board, 239 nets, `build/drc/
   vvv104-six-r336.json`).  **Stopped 2026-11-08 00:12 at the owner's
   word**, to think: the state kept is 309 left (`state.dsn`/`state.ses`
   of 21:35; the chunk in progress is lost by design).  The rate says
   the rules or the placement, not the passes: 0.25 mm track and 0.2
   clearance let one track between a DIP's pins.  The choices, the
   owner's: tracks 0.2 / clearance 0.15 (two between pins, a fab's
   6/6 mil) and route again; another placement; eight layers; or the
   rest by hand in KiCad.  The jumpers E3/E4 are pads on the board
   either way, so the 50 Hz change (item 12) touches no copper.  Then
   the DRC of the routed board, the silkscreen's warnings, Э3's board
   from it.  **The owner's choice** (2026-11-09): **eight layers**, as
   the 1991 board - signals on F, In1, In3, In4, In6 and B, the ground
   plane on In2, +5 V on In5 - and Э3's board first, as the paper
   schematic draws it (6b closed); the owner's board made from it.
   Э3's routing from the empty board began the same day (`build/route`,
   `run 8 3`): unrouted after each pass 331, 199, then by chunk 34, 17,
   15, and 15 for three chunks more - stopped by itself 2026-11-10
   05:10 (six layers had 309 after two days).  Put on a copy
   (`build/route/ns4-routed15.kicad_pcb`: 11433 segments, 513 vias),
   `pcb.py check` 0 differences, KiCad's DRC **0 errors** (60 warnings,
   the silkscreen's; `build/drc/ns4-eight-r15.json`) and 15 unconnected
   in 9 nets: АД12 H (3), А0 H (4), РАЗР ОЗУ L (3), Р2 H, ДЧТ L, ПМЛБ L,
   СИНХР3 L, РВУ1 H.  Left at that (2026-11-10, the owner): the board
   takes the 1991 copper instead - every part placed where the 1991 board
   had it (`netlist/placement-1991.csv`, both boards, `pcb.py check` 0
   differences, KiCad's DRC no error on the placed board), Mick's outer
   layers to be laid as they are and the inner ones routed.  That routing
   was of the old placement and is not carried over.  **Mick's outer
   layers laid** the same day (`docs/plan.md` 8d): ~47 m of track on
   F, In1, In6, B, 685 vias, locked; both boards `pcb.py check` 0
   differences and KiCad's DRC no error (the warnings: silkscreen, and
   the tracks and vias that end where the 1991 copper goes inside).  A
   first routing of what is left over that copper is under way
   (`build/route1991`).
6. Э3's board, stage 6b - **draws both modes as the emulator, with a
   fitted speed** (2026-11-09): with C70 modelled the typical chain to
   D70's enable lost 640 x 200's left edge by ~12 ns, in continuous time
   too; serial boards drew it clean, so Э3's board takes D30, D21, D14
   and D70 at 0.55 of their delays (`SERIAL_SPEED`, fitted, not
   measured).  Right at typ and min; at max every line's first word is
   a point off (the test may_fail there, and fails; it passed before
   only by the corners' slack, which now looks at the line's phase -
   `docs/findings.md`, D70, "Э3's board with the serial chain's speed",
   "The slack no longer hides the race").  Since: the fit taken out
   (2026-11-14) and the owner's fix made the standard build
   (2026-11-15) - `docs/findings.md`, D70.
7. The cell 000:000 at max from an unseeded power-up (step 6, the games
   diskette's boot): 900 reads of it not as written, where ОСА's run
   had 2.  Looked into: the bench's watch took the strobes standing low
   at its first tick for a write no chip made; all the reads are the
   processor's in the first 0.207 s, before the cell's first write.
   The watch fixed, with a test.  Closed.
8. Did the keys click in BIRDS and Saboteur 2 on the machine under
   Omega?  Asked of the owner (`docs/vv51.md` §13, 13): it tells what
   КР580ВВ51А does with a character written while TxEN is off - the
   model keeps it in the shift register, and the games' 231 ("no key
   click") then never reaches the keyboard.  **The owner's answer
   (2026-11-07): in Saboteur 2 the keys did not click** - the game's
   command turned the click off, as the emulator's keyboard notes have
   it (`docs/hardware/keyboard.md`, 231); BIRDS he never had.  So on
   the machine the 231 reached the keyboard, where the model holds it
   for a TxEN that the game (its command 064 leaves TxEN off) never
   gives: the model's choice is contradicted, unless the click was
   already off at Omega's prompt - asked back.  **The owner's second
   answer (2026-11-07): the keys clicked before the game and not in it**
   (the auto-repeat's clicks, he says - the МС 7004's own sound).  The
   alternatives looked at before the model was turned: Omega's own files
   write the keyboard's command register nowhere (the kit's 18 .SYS and
   .SAV scanned; the two hits in DZ.SYS and MZ.SYS are PC-relative
   offsets), so the prompt's command is ROM-B's 006; ROM-B turns TxEN on
   only in its bell (166074) and lamp (177042) routines, which a game
   drawing its own screen does not reach; D22's -DTR, which the game's
   064 drops, goes through D28 to the С2 port's circuit 108, not to the
   keyboard; and Saboteur 2 itself (`SABOT2.DAT`, its init at 1000 and
   its keyboard handler at 1422) writes 065 - TxEN on - only on the key
   code 3 that leaves the game.  So the 231 was sent with TxEN off, and
   `rtl/chips/kr580vv51*.sv` now sends what is written whenever -CTS is
   low, TxEN gating the TxRDY pin alone (`docs/vv51.md` §7, §13 13, §14;
   `test_kr580vv51` turned over; every corner's tests run).  Closed.
9. Saboteur 2's loading on the board: 20 s, a block a turn of the
   diskette (step 6, the games), where the emulator takes 7 to 8 s from Return to the menu with
   a controller that knows no turning.  Both handlers begin a request
   with Read Address, so the board's 240 ms a block is what the code
   and a diskette at 300 rpm give - if the controller's model is right
   about a Read Sector given just after its ID has passed.  The run of
   the same game from Omega's own system diskette (`build/games-omega`,
   2026-11-06 23:09) typed into a dead keyboard (item 1); its second
   try, without EX.SYS (`build/games-omega2`, 2026-11-07, all three
   corners to their end at 52 s; max with 355 102 video requests lost
   as in the boots and its fetches 6 % behind typ's - item 10), shows
   **the same 20 s under Omega's
   handler**: Return at 24.68 s, the title's picture at 28.5 s on typ,
   min and max alike (`build/games-omega2/min42.png`; the program's
   own load 3.8 s, the dec run's 1.8), then the diskette read a block
   every 240 ms from 29.2 s to 49.5 s - 20.3 s against the dec run's
   20.4 (16.47 to 36.83 s) - then 2.4 s of disk work without the pauses,
   and the title cleared at 51.8 s, where the run ended (the dec run's
   menu came 2.6 s after its clearing).  So the block a turn is not the
   handler's - both give it - and the question stays with the
   controller's model: a Read Sector given just after its ID passed,
   and whether a real diskette took as long under Omega's handler (the
   dec kit is our own build from DEC's sources, the owner reminds - no
   such system ran on a machine, so only Omega's 20 s can be asked
   about).  (A first reading of this run, written and withdrawn the
   same morning, took the title's picture for the whole game loaded.)
   **The owner (2026-11-07): he does not remember, but 20 s seems too
   long.  Measured** (`build/disk-turn/typ.log`: 400 ms from the 30 s
   snapshot of the typ run, every fetch): one block's cycle is the
   game's own.  At 30.013 s the handler has Read Address's ID (13 ms of
   waiting for it at 153666), sets the registers and gives Read Sector
   at 30.0132; it then waits for the first DRQ at 153356-153366 for
   **181.5 ms**, takes the 512 bytes in 16.35 ms (a byte every 32 us)
   and returns to the game at 30.2111; the game spends **22.3 ms** in a
   loop between its 1364 and ROM-B's 167042 - the ROM's byte-by-byte
   copy through the bank register 177400, 43 us a byte - and gives the
   next request, whose Read Address is at 153054 at 30.2344.  So between
   one block's last byte and the next request 23 ms pass; the next
   block lies two sectors on (the handler's 2:1), its ID passes 21 ms
   after the last byte - before the request is made - and Read Address
   then returns the ID after it; Read Sector finds the wanted one a
   turn later: 200 ms + 2 sectors = 240 ms a block, 85 blocks 20.4 s.
   A WD1793 with a diskette at 300 rpm, Omega's FORMAT's physical order
   1..10 (`sim/board/drive.h`, from the disassembled formatter), this
   handler and this game's per-block copy give no other time; the
   emulator's 7 to 8 s is its controller's with no angle, and its
   `docs/kb/TODO.md` says what a turning diskette takes.  Closed: the
   machine's, not the model's.
10. The processor's pace at max.  At a system's prompt the board at max
   makes 4.4 % fewer fetches a second than at typ, and at min 0.65 %
   more (the games diskette's boot, 13.5 to 14.5 s: max 170 645, typ
   178 451, min 179 609 a half second); the games' stages at max are 4
   to 5 % of their fetches behind, BIRDS' title a second later.  Through the ROM's start the
   three make the same fetches (77 135 in the first 0.3 s, `build/pace`)
   - the difference is in programs that run from the dynamic RAM.
   Measured at the prompt (`build/pace/p<corner>.log`, 20 ms of every
   fetch from the snapshot at 14 s): 2.803 us a fetch at typ, 2.929 at
   max, 2.784 at min; the same instruction takes longer at max by a
   part of a microsecond - 142606 always 4 us at typ and min, 4 or 5 at
   max; 110750 1.57 us on the average at typ, 2.00 at max.  The step is
   of the size of T-11's READY slip (a microcycle, 0.4 us;
   `docs/t11-model.md`), READY being `ЗАДЕРЖ L` from D98 - the
   processor waiting for the video's read of the memory.  Not shown:
   the bench prints a fetch's time to the microsecond and has no count
   of the slips.  The owner's word (2026-11-07): make the count.
   **Counted** (`sim/board/ready_slips.h`, the same 20 ms again in
   `build/pace2/<corner>.log`, fetches to the tick): the READY slips are
   **not** it - 245 at typ, 245 at min, 231 at max, all in data cycles,
   none in a fetch, 0.6 % of the time at every corner.  The same
   instruction with no slip still takes 3T more at max (`TST (SP)+` at
   147326: 18T at typ, 21T at max, every time), and the bus unit's
   trace tick by tick showed where: **the processor's clock is held**.
   `ПТС H` is D24.2's output; D24.1, clocked by `ПВАС H` with `ВУ L` on
   D and reset by the video's request `ТРВЗУ H` (D98.5), holds D24.2
   through D23.4 (К555ЛЕ1) until the video has had the memory - the
   clock's high phase lasts 32 ticks at typ and 47 at max where the
   clock's own is 8.  In the 20 ms: 6098 holds for 165 752 ticks at typ
   (6.9 % of the time, 27 ticks a hold), 5774 for 151 248 at min
   (6.3 %), 6428 for 263 504 at max (11.0 %, 41 ticks a hold).  The
   difference max - typ, 97 752 ticks, is 4.1 % of the 20 ms - the
   4.3 % of fetches max is short of.  So the pace at max is the К555
   delays on the hold's release (D98 to D24.1's reset, D23.4, D24.2's
   D) at their maximum, each hold let go a 15 MHz edge or two later;
   the board's own.  And a number for the machine itself: at typ the
   processor waits for the video's reads 7 % of its time in code run
   from the DRAM, plus the slips' 0.6 % - which the emulator, with no
   video in its memory, does not wait (item 11).  Closed.
11. The emulator against the board (the owner, 2026-11-07: "the honest
   test of the emulator, since the circuits agree" - to be checked in
   a branch of its repository under its rules).  What the board shows
   it differs in, with the Э3 side checked on the scan:
   - *The flash.*  D59.2 (К555ИЕ19, Э3 sheet 4: C = `КСИ Н` pin 13, R
     grounded, Q4 pin 9 = `ПКЛ Н`, Q8 pin 8 = `ТМ Н`; both netlists and
     the scan) turns `ТМ Н` every 8 frames: 3.1 Hz at 50 frames a
     second (3.75 at 60) - the ТО's "F = 1: the colour changes with the
     background at 3 Hz" (`NS4-techdesc.md`, the attribute word).  The
     emulator toggles every 30 frames (`Screen.cpp`, from its first
     commit, no source given; its `video.md` says "not 3 Hz" against
     the ТО).
   - *The frame rate.*  A jumper (`netlist/variants.md`): E4 fitted and
     E3 open - the sheet-1 table's base build and `-02`, and the
     assembly drawing's standard list - gives 60 Hz (260 lines); `-01`
     and `-03` have E3 alone, 72 Hz; 50 Hz needs both, which no build
     has.  The boards photographed - the owner's, Frolov's, Radon17's -
     carry E3 alone, **72 Hz** (2026-11-19, the owner's close-ups; earlier
     notes here said the photo could not be read and argued 50 Hz from
     the kits' clock and from banks keeping time - the photos read, and
     the bank program of the collection asks for no time:
     `netlist/variants.md`).  The two bureaus' kits count 50 a second,
     so on these boards their clock runs 1.44 times fast.  The emulator
     starts at 50 Hz (its v1.21.0); the generated boards carry E3 alone,
     72 Hz, since the standard build of 2026-11-15.
   - *The timer's decoding and the keyboard's clock* (item 1): the
     emulator had the ВИ53 at 177520-526 for writes and 177500-506 for
     reads.  The board: D80 decodes `АД05`-`АД07`, so a chip's 010
     registers come again at +010, +020, +030 for *writes* (WR is `ДЗП`
     straight); but the ВВ51s' and the ВИ53's RD is `ЧТ51 L` = D79.4
     (К555ЛЛ1) = `ДЧТ L` or `АД04 H`, so they are *read* only with bit
     4 clear - the T-11 reads before it writes, and a read at the +020
     half must not pop a receive buffer or step a counter's byte
     sequence; the ВВ55s and the ВГ93 take `ДЧТ L` itself and answer
     both halves.  Found on the way: both ROMs program counters 0 and 1
     (the baud clocks) through 177506/177500/177502 (ROM-B 160070), and
     the emulator was dropping those writes - its ВВ51 needs no clock,
     so nothing showed.  So EX.SYS's write leaves the emulator's
     keyboard alive where the board's dies.
   - *The diskette's turning* (item 9): 7 to 8 s for Saboteur 2 where
     the board, a block a turn, takes 20 - the game's 23 ms between
     blocks miss the next sector's ID by 2 ms, so the machine took the
     20 s too (item 9, closed).
   - *The processor's waits for the memory* (item 10): on the board the
     video's reads hold the processor's clock 7 % of its time at typ in
     code run from the DRAM (and READY slips take 0.6 % more); the
     emulator runs its processor at the microcycle table's pace with no
     such wait, so its programs in RAM run some 8 % faster than the
     machine's.  **The instruction times themselves agree exactly**:
     the emulator stepped from its own state at the prompt
     (`build/pace2/emu/steps.txt`, 4000 instructions with their cycle
     counts) against the board's 20 ms (`build/pace2/<corner>.log`,
     each fetch's time to the tick, its slips and held ticks) - at 113
     of the 114 addresses the loop visits, the board's time between
     fetches less the holds and 3T a slip is the emulator's count to
     the T (12 = 12.00, 18 = 18.00, 33 = 33.00, ...), at typ and at max
     alike; the one left, `BR` at 142430, is the emulator counting the
     timer interrupt's entry into the branch (36 against 12).  So the
     emulator's T-11 timing is the board's; what it lacks is the
     memory's holds.
   **Done in the emulator's branch `board-timings`** (its repository,
   2026-11-07, five commits off its main 4325511, nothing pushed, the
   owner's to test from `package/` and to merge): the flash every 8
   frames in both renderers (the SDL frontend fed the host's frame
   count to it, now the machine's); the default 60 Hz with every host
   pacer on the machine's `frameMs()` (old states keep their own rate;
   the tests that counted seconds in frames rescaled); the register
   decoding as D80, D79.4 and the wire have it, with six core tests;
   the keyboard's baud clock and the diskette's turning assessed in its
   `docs/kb/TODO.md` (75 and 150-200 lines, each with its tests named).
   A finding of its own, read the wrong way round at first: the RT-11
   kits are generated for a 50-cycle clock (`CLOCK = 50.` in
   ms0515-devel's SYCDEC.MAC, no kit reads РВК at 177602) - written
   here as "so TIME ran 20 % fast on the 60 Hz machine", then as "the
   kits were the measurement: the machines ran at 50 Hz" - also wrong:
   the boards photographed run at 72 Hz (above), so the kits' TIME runs
   1.44 times fast on them.  The
   emulator's default is 50 Hz again (its PR after #127); its clock test
   counts the monitor's minute as 3000 ticks, a minute.

12. **The board at 50 Hz** (2026-11-08, the owner's word "как машина"):
   E3 fitted beside E4 in `netlist/analog.csv`, so `РВК1 Н` is grounded
   and the sync PROM D13 counts its 50 Hz page - 312 lines, 19.97 ms a
   frame, the flash at 3.1 Hz; `rtl/board/ns4.sv` and `ns4_machine.sv`
   made again (`РВК1 Н` is the GND net now, as `РВК0 Н` was).  What the
   change touched in the tests: `test_board` expects 312-line frames and
   СТАРТ held two of them (39.9 ms, was 33.3); `screen_compare.h` finds
   the 640 x 200 area at any line of the frame (it is at line 59 of 312
   where it was at 35 of 260) and knows the board's one sample of ink
   before paper at a word's edge after an inverted flashing word (item
   3), which the picture tests' frame now falls on - 10 samples at typ
   in 320 x 200, each the first sample of a word after a flashing one,
   each the word's ink where its paper is; without the rule the test
   would need a sample of slack at typ as at the corners.  Nothing else
   changed at typ: Э3's board still draws 640 x 200 one point to the
   right (1305 samples, item 6b - the race is in the line's timing from
   D21, whose page is the same at 50 and 60 Hz, so the frame's page
   could not have changed it, and did not).  Three corners' tests: 77
   of 77 at typ, min and max (`build/corners-vv51/ctest*-*.log`; the
   corners' boards have to be generated again after a netlist change -
   `tools/board.py corner min|max build/<corner>/board`, which conan's
   generate step does and a bare cmake build does not: the first min
   run was of the 260-line board and said so).  The baseline's frame
   counts before this date (items 1, 3,
   9, the boots' seconds) are of the 260-line board; a second is a
   second, the frames in it fewer.  The board did not stay at 50 Hz:
   since 2026-11-15 (665ff6b) `netlist/analog.csv` has E3 alone, E4
   open - 72 Hz, 262 lines, as on the boards photographed (item 11,
   `netlist/variants.md`).

## Said from memory before this walk, and wrong

Kept as the reason for the rule "a state only from the files":

- "Waiting for Frolov's answer": nobody asked him anything; he is the
  author of the 2009 museum photos.  The question of
  `docs/evidence/d70-left-edge` is asked of the owners of working
  machines, on the forum, and has no answer.
- "Stage 8b not begun": done on 2026-11-03 as test ROMs (`docs/plan.md`
  8b now says so).
- "At the min corner the screen is clean" (plan 7b) read as covering the
  picture tests: it was of ROM-B's screens, before those tests were.
- The comparison outputs (`netlist/copper.json`, `compare.txt`, ...)
  "kept in the repository": they are in `.gitignore`.
- The first boot runs of this walk, launched without `keyboard` from a
  command remembered, not written anywhere: two hours of the ROM's
  self-test.  The command is in `docs/map.md` now.
- "The 42 ticks: the board's controller writes its field a byte and a
  part before the layout's place" (commit 4761fe4, as a likely cause,
  and for an hour as confirmed in the working tree): a guess that fitted
  one number.  The field is at its place and was a byte short; the ticks
  are the first cell after the CRC (step 6).
- "Omega's screen at its end, per the emulator: the banner and a cursor
  under it": that picture was the emulator's on ROM-A, its default, where
  Omega stops after its banner.  The board runs Omega on ROM-B; on ROM-B
  the emulator ends as the board does (step 6).
