# Typing with Typer Felix

this is an edutainment game in the style of ones from the early 80s designed to teach kids how to type this game was designed for the Apple IIe (with an 80-column card installed) and the idea is that typer Felix (an orange cat) has hired you as his apprentice and now you must complete tasks around the village while learning how to type.

note: no AI was used to code this game! it was all written in C and then compiled with cc65 and applecommader.

## What is included

- **Home Row Fish Market:** twelve drifting, letter-labelled fish; practice
  `A S D F J K L ;`. A correct key catches the fish. A wrong key or timeout
  loses that fish and plays a soft splash/buzzer.
- **Mouse Chaser:** twelve word-carrying mice and a 24-word pool. Type the word
  before the mouse reaches its hole. Wrong keys leave you on the same letter.
  After each group of four targets, an error rate strictly below 5% raises
  movement speed by 15%, rounded to the nearest whole percent, up to 240%.
- **Morning Gazette:** eight case-sensitive sentences with spaces, numbers,
  punctuation and Shift practice. Accepted sentences scroll through a six-line
  printed edition in full-screen 80-column text.
- Orange artifact-color Felix with idle, paw-swipe, sleepy, typo/ear-scratch
  and typing poses; bitmapped fish, mice and labels.
- Speaker key clicks and short rising/falling tones.
- Accuracy, approximate WPM and session badges. Complete eight of twelve
  catches (or all eight Gazette lines) with at least 80% accuracy for a badge.
  All lessons are available from the menu; the suggested order is 1, 2, 3.

## Hardware

- An Apple IIe, original or enhanced, at **normal 1 MHz speed**.
- 64 KB main RAM. **80-column card required for the Gazette**; a 128 KB IIe
  with an extended 80-column card is recommended.
- NTSC 60 Hz by default. Press `V` at the menu for PAL 50 Hz WPM calculation.
- A color composite display/emulator color mode to see orange artifact color.
  A monochrome monitor still displays the shapes.
- ProDOS 2.4.3 is included in the bootable game disk. No separate boot disk
  or BASIC.SYSTEM is needed.

This version deliberately uses **standard hi-res**, not double hi-res:
280×160 visible graphics plus the four-line text window in arcade modes.
That is one of the rendering options in the brief and avoids auxiliary-memory
graphics requirements. The Gazette is pure 80-column text, with a small
text-character Felix/typewriter animation in the masthead.

## Build

Install cc65, GNU Make and Node.js (Node is only needed for disk packaging).
The required commands are:

```sh
cd native/typer-felix
make
make disk
make check
```

`make` calls:

```sh
cl65 -t apple2 -C apple2-hgr.cfg -Oirs -I src \
  -m build/felix.map -Ln build/felix.lbl -o build/FELIX \
  src/main.c src/video.c src/hardware.c src/lessons.c src/protect.c src/timing.s
```

Outputs:

| File | Purpose |
| --- | --- |
| `build/FELIX` | AppleSingle executable; includes ProDOS BIN type/load metadata |
| `build/FELIX.bin` | Raw payload, load and entry address **$0803** |
| `build/FELIX.SYSTEM` | cc65 ProDOS launcher, named to load the adjacent `FELIX` |
| `build/felix.po` | 140 KB **bootable ProDOS-order game disk**, distributed as `typer-felix-bootable.po` |
| `build/felix.map`, `build/felix.lbl` | Link map and debugger symbols |

The compiler target is `apple2` rather than `apple2enh` intentionally: the C
runtime emits 6502 instructions, so an **unenhanced IIe** can run it. The
graphics and keyboard code still depends on IIe hardware (not an Apple II+).

## Run in an emulator

Use an Apple IIe-capable emulator, such as AppleWin or MAME, configured for
an Apple IIe with an 80-column card and normal speed.

1. Insert `typer-felix-bootable.po` (or locally built `build/felix.po`) in drive 1.
2. Cold boot / power cycle the emulated Apple IIe.
3. Wait for ProDOS to load; the Felix menu starts automatically.
4. Select `1`, `2` or `3` at the menu.

If you prefer to use this as a second disk after booting your own ProDOS
environment, launch `FELIX.SYSTEM` from its launcher. From BASIC.SYSTEM:

   ```text
   -/TYPER.FELIX/FELIX.SYSTEM
   ```

If using another disk utility instead of the provided image, import `FELIX`
as **AppleSingle**, preserving its BIN type and auxiliary load address $0803,
then add `FELIX.SYSTEM` with ProDOS type SYS ($FF) alongside it. Do not
import the AppleSingle header as part of the raw program. The raw `.bin`
alternative needs type BIN ($06) and aux $0803 explicitly.

No Apple ROM is bundled. The builder copies the boot blocks and operating-system
file unchanged from the official ProDOS 2.4.3 release, verifies the source
disk's SHA-256, and places `FELIX.SYSTEM` first for automatic startup.
It preserves ProDOS file metadata and includes the cc65-provided loader.
See `THIRD_PARTY.md` and `vendor/README.md` for attribution and provenance.

## Manual code check (copy protection)

At every boot, before the menu, the game shows a random code number (1-5) from
the "Apprentice's Code Ledger" in `MANUAL.md` (Appendix E) and asks for its
6-digit code. A wrong code shows a Village Gazette "software pirate" extra,
then asks for a different code number. After a second wrong code the report
is shown and the program exits to ProDOS. The codes live XOR-masked in `src/protect.c`,
