# Slapjack on the DE1-SoC

A two-player Slapjack game running on the DE1-SoC's RISC-V processor. It uses VGA output with double buffering, interrupt-driven pushbutton input, and sound through audio FIFOs.

![Gameplay demo](img/slapjack.gif)

## How to play

Cards flip onto the table one at a time, alternating between players. When a **Jack** is flipped, the first player to hit their assigned button wins the round.

| Control | Action |
|---|---|
| `KEY0` | Start game / Player 1 slap |
| `KEY3` | Player 2 slap |
| `KEY2` | Continue after a round is won |

When the deck runs out, the player who won the most rounds wins the game.

## How it works

The game is a 12-state FSM driven from `main()`. Button presses arrive asynchronously through a machine-external interrupt (IRQ 18), so a slap is registered on the edge without polling. The Interrupt Service Routine (ISR) only accepts input while `slap_window_open` is set, which keeps early presses from being registered.

## Project layout

```
src/
  main.c          game FSM
  game.c/.h       deck state and card helpers
  input.c/.h      KEY interrupts, trap handler, interval timer
  graphics.c/.h   pixel buffer, sprites, flip animations
  audio.c/.h      audio playback
  hw.h            DE1-SoC memory map
  assets/
    cards.c/.h    52 card sprites and card back
    screens.c/.h  backgrounds and win/tie banners
    sounds.c/.h   sound effect samples

```

Then load `build/slapjack_single.c`.

## Changing the art

```sh
python3 tools/export_png.py                                  # dump current sprites to assets_png/
python3 tools/img2c.py my_card.png jackS --size 75x107       # convert a new image
```
