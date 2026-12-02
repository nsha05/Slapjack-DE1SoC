# Slapjack on the DE1-SoC

A two-player Slapjack game running bare-metal on the DE1-SoC's Nios V (RISC-V) soft processor. It uses VGA output with double buffering, interrupt-driven pushbutton input, and sound through the audio codec.

![Screens](docs/img/screens.png)
<sub>Intro, mid-game, and game-over screens, composited from the game's own sprite data.</sub>

## How to play

Cards flip onto the table one at a time, alternating between players. When a **Jack** shows up, LED9 lights and a slap window opens. The first player to hit their button takes the round.

| Control | Action |
|---|---|
| `KEY0` | Start game / Player 1 slap |
| `KEY3` | Player 2 slap |
| `KEY2` | Continue after a round is won |

| LED | Meaning |
|---|---|
| `LEDR1` / `LEDR3` | Player 1 / Player 2 is flipping |
| `LEDR9` | Jack on the table: slap now |
| `LEDR0` / `LEDR1` | Who won the slap |
| All on | Game over |

When the deck runs out, whoever won more slaps wins the game.

## How it works

The game is a 12-state FSM driven from `main()`. Button presses arrive asynchronously through a machine-external interrupt (IRQ 18), so a slap is registered on the exact edge with no polling. The ISR only accepts input while `slap_window_open` is set, which keeps early presses from counting.

```mermaid
stateDiagram-v2
    [*] --> INTRO
    INTRO --> WAIT_START: KEY0
    WAIT_START --> P1_FLIP
    P1_FLIP --> P1_ANIM
    P1_FLIP --> JACK_DETECTED: jack
    P1_ANIM --> P2_FLIP
    P2_FLIP --> P2_ANIM
    P2_FLIP --> JACK_DETECTED: jack
    P2_ANIM --> P1_FLIP
    JACK_DETECTED --> WAIT_SLAP: open slap window
    WAIT_SLAP --> WINNER_1: KEY0 IRQ
    WAIT_SLAP --> WINNER_2: KEY3 IRQ
    WINNER_1 --> WAIT_START: KEY2
    WINNER_2 --> WAIT_START: KEY2
    P1_ANIM --> END_GAME: deck empty
    P2_ANIM --> END_GAME: deck empty
```

- **Graphics:** 320×240 RGB565 frames are drawn into a back buffer, and the buffers swap on vertical sync to avoid tearing. All 52 cards plus the card back are 75×107 sprites stored as C arrays.
- **Input:** `mtvec` points to a custom `trap_handler`, which decodes `mcause` and dispatches to the KEY ISR.
- **Timing:** the interval timer paces turns at 3 seconds.
- **Audio:** 8 kHz samples are written into the audio codec FIFO for the slap sound.

## Project layout

```
src/
  main.c          game FSM
  game.c/.h       deck state and card helpers
  input.c/.h      KEY interrupts, trap handler, interval timer
  graphics.c/.h   pixel buffer, sprites, flip animations
  audio.c/.h      audio codec playback
  hw.h            DE1-SoC memory map
  assets/
    cards.c/.h    52 card sprites + card back, plus the all_cards lookup table
    screens.c/.h  backgrounds and win/tie banners
    sounds.c/.h   sound effect samples
tools/
  amalgamate.py   bundle src/ into one file for CPUlator
  img2c.py        PNG -> RGB565 C array
  export_png.py   C arrays -> PNGs
```

## Building

**On the board** (Intel FPGA Monitor Program / RISC-V GCC): add every `.c` file in `src/` and `src/assets/` to the project.

**On [CPUlator](https://cpulator.01xz.net/?sys=rv32-de1soc)**, which only accepts a single file:

```sh
python3 tools/amalgamate.py
```

Then load `build/slapjack_single.c`.

## Changing the art

```sh
python3 tools/export_png.py                                  # dump current sprites to assets_png/
python3 tools/img2c.py my_card.png jackS --size 75x107       # convert a new image
```
