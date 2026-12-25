# НС4 anew: for the fab and the bench

The board of `docs/plan.md` 8: Э3's system board (НС4 rev. 3А) on eight layers,
every part where the 1991 board had it, the outer layers Mick's traces of the
1991 copper (zx-pk.ru 15146 #271), the inner ones routed anew
(`tools/pathfind.py`).  It is `kicad/ns4.kicad_pcb`.  Checked: every pad on its
netlist net (`tools/pcb.py check`), the copper read back without its net names
equal to the netlist (`tools/readback.py`), KiCad's DRC no error and nothing
unconnected, the supplies (`docs/pcb/power.md`).

Not built yet: nothing here has been on a bench.

## The files

`python tools/fab.py` (KiCad's command line as `$KICAD_CLI` or on the PATH)
writes `build/fab/ns4/` (attached to the releases as `ns4-gerbers.zip` and
`ns4-assembly-top.pdf`; `docs/release.md`):

- `ns4-gerbers.zip` - what a fab takes: the eight copper layers, both masks,
  both silkscreens, the outline, the drill files (plated and not, apart) and
  their maps, and KiCad's job file;
- `assembly-top.pdf` - the parts' outlines and names on the parts' side;
  the parts the standard build leaves out crossed out, the two it adds by
  hand (W1, R81) as lines from pin to pin;
- the parts list is `docs/pcb/bom.md` (`tools/bom.py`).

## What to order

| | |
|---|---|
| Layers | 8, in this order: F.Cu (1), In1 (2), In2 (3, the GND plane), In3 (4), In4 (5), In5 (6, the +5 V plane), In6 (7), B.Cu (8) |
| Size | 290.1 x 230.1 mm, 1.6 mm FR-4 |
| Copper | 35 um outside; inside 35 um is what `power.md` reckons with (18 um doubles its static drop, still under 10 mV) |
| Narrowest track, gap | 0.19 mm, 0.2 mm (the 1991 runs 0.25 mm, narrowed only where the traces' error leaves less room) |
| Holes, plated | 0.5 mm x 819 (vias, every one on a hole of the 1991 board), 0.8 x 2150, 0.9 x 6, 1.0 x 268, 1.2 x 9, 3.2 x 3 |
| Holes, bare | 2.85 x 2, 3.2 x 4, 4.8 x 6 (the 1991 board's mounting holes) |
| Finish | any (HASL, ENIG); mask and silkscreen both sides |

A board this size on eight layers is not cheap; the price is the size, not a
fine rule - nothing here needs more than a fab's standard eight-layer process.

## Before ordering: what to hold against the real parts

The holes stand where the 1991 board's are; their diameters and the parts'
bodies are partly read, partly reckoned.  Worth checking with the parts in hand:

- ОНП-ЖГ-79 (XP3, XP5, XP6): the pins' pitch (~2.9 mm, from the 1991 holes)
  and their diameter (1.0 mm);
- ОНЦ-КГ-4-5/16-Р (XS2, DIN-5): drawn by hand (`kicad/ns4.pretty`);
- СП5-16ВА (R27, R31, R40, R50): the corner of three pins;
- К53-14 (C1, C2, C10, C11) 25.4 mm, К10-17 5.08 mm, the resistors 12.7 mm.

## The options

As the netlist has them (`netlist/analog.csv`; why: `netlist/variants.md`):

| Part | As delivered | What it does |
|---|---|---|
| E1 | fitted | a wire in place of a resistor |
| E2 | fitted | С2 circuit 108 to XP5.5 |
| E3 | fitted | РВК1 Н to ground: E3 alone, the 72 Hz page - as on every НС4 photographed (the owner's, Frolov's, Radon17's) |
| E4 | not fitted | РВК0 Н to ground: with E3, the 50 Hz page; alone, the 60 Hz one |
| E5 | fitted | the 15 MHz oscillator into ТС15 Н |
| E6 | not fitted | the speaker to XP6.11 |
| E7, E8 | fitted | ЧТМАГ Н to SA1's contacts 6 and 10 |
| E9 | 1-2 | the board's own: D80.5 on `ВБРЕГ L` as Э3 draws it; 2-3 for the RAM-disk module (`netlist/pcb_parts.csv`) |
| SA1 | 1-20, 3-18, 5-16, 7-14, 9-12 closed | the base build: the МС 7004 keyboard on XS2 |
| XS3, XS4 | ROM-B | the two К573РФ4 (D65, D77) in sockets; ROM-A runs Rodionov's disk, ROM-B the Omega kit (`docs/findings.md`) |
| C70, D70.15, W1 | C70 not fitted; D70's pin 15 lifted off its pad, the wire W1 from it to GND (D57.10) | the standard build (owner, 2026-11-15): D70 always enabled, as on the owner's board - the left edge of the picture right at every corner of the chips' delays, where Э3 as drawn loses it on the model (Known risks).  The copper is the 1991 board's, so this is done by hand, as on his board |
| R81, VT1.14 | VT1's pin 14 lifted off its hole, 620 kOhm (R81) from it to R38.1 (`МОНО`) | on every НС4 photographed; not on Э3 nor the assembly drawing - a later change on the monochrome output |

## Assembly: the changes made by hand

The copper stays as the 1991 board's, as Э3 draws it; what the boards
seen carry beyond Э3 is made at assembly, off the copper
(`netlist/assembly_parts.csv`, `netlist/assembly.csv`; `docs/pcb/bom.md`
lists the parts).  On `kicad/ns4.kicad_pcb` the parts left out are marked
not fitted, without a body, and W1 and R81 are bodies from pin to pin with
no pad (`tools/pcb.py standard`); a lifted pin does not show in the 3D view.

The left edge (`docs/findings.md`, D70), as on the owner's board:

1. leave C70 out (its pads, by D85 towards D84, stay empty);
2. before soldering D70 (К555КП11 / 74LS257) bend its pin 15 (OE) out so it
   misses its hole - or, if a socket is used, bend it on the chip;
3. solder a short wire (W1) from that pin to GND: D57.10 is the nearest
   ground pin, as on the owner's board.

The monochrome output, as on all three boards photographed:

4. before soldering VT1 (КТ677АС) bend its pin 14 (collector 4) out so it
   misses its hole;
5. solder R81, 620 kOhm, from that pin to R38's lead on `МОНО` (R38.1).

The jumpers: E3 only (72 Hz, as on those boards); E4 and E6 left open.

The chips: at D47 fit a КР1533ТМ2 (SN74ALS74A), as the owner's board
has, rather than ПЭ3's К555ТМ2.  The video's memory request runs on
D47's delay; with every К555 at its slowest the board loses one now and
then (eight points repeated for a frame), with the КР1533 the boards
carry, at no corner (`docs/findings.md`, the module on the model: the
streaks at max; 6b, "The boards' own chips").

The model of this build is the board model's default (the switch `s_D70_15`
0, the MiSTer core's default too); it passes every picture test at every corner.

## The first power-on

A laboratory supply with current limits; the techdesc's figures (table 2) are
the most the board draws: +5 V 2 A, +12 V 0.1 A, -12 V 0.02 A.

1. The bare board: no short between +5 V, +12 V, -12 V and GND (an ohmmeter,
   both ways).
2. The passives, the sockets and the connectors fitted, no chip: the same again.
3. The chips (the four socketed ones left out): power with the limits at 1 A,
   0.1 A, 0.05 A; the currents well under the techdesc's.  The two
   oscillators running: 8 MHz on BQ1 (D15), 15 MHz on BQ2 (D91).
4. ВГ93 (XS5), the processor (XS6), the ROMs (XS3, XS4) in their sockets; the
   limit on +5 V at 2.5 A; a monitor on XP6 and the keyboard - the ROM's own
   start, as on the machine.

## Known risks

- **The picture's left edge** (`docs/findings.md`, D70): on the model Э3's
  board as drawn (C70 fitted, D70.15 on `~D14.3`) loses the race to D70's
  first clock of a line at the typical and the slowest delays - point 0 cut.
  The standard build avoids the race altogether (Assembly, above); a board
  built as drawn is left to the chips as fitted.
- The inner layers are new, not the 1991 board's (no scan shows them); what
  they must join, to ring out on a real board: `docs/pcb/inner-layers.md`.
