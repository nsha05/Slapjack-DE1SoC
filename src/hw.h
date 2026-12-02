#ifndef HW_H
#define HW_H

// DE1-SoC memory-mapped peripherals
#define LEDR_BASE   0xFF200000
#define KEY_BASE    0xFF200050
#define TIMER_BASE  0xFF202000
#define PIXEL_BASE  0xFF203020
#define AUDIO_BASE  0xFF203040
#define VGA_CHAR_BUFFER ((volatile char *) 0xC9000000)

#define KEY_MASK ((volatile int*)(KEY_BASE + 8))
#define KEY_EDGE ((volatile int*)(KEY_BASE + 12))

#define MSTATUS_MIE (1 << 3)
#define MIE_KEY_IRQ (1 << 18)

extern volatile int* led;
extern volatile int* key;
extern volatile int* timer;

#endif
