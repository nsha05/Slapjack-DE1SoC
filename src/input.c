#include <stdint.h>
#include "hw.h"
#include "input.h"

volatile int* led   = (int*)LEDR_BASE;
volatile int* key   = (int*)KEY_BASE;
volatile int* timer = (int*)TIMER_BASE;

volatile int slap_window_open = 0;
volatile int slap_winner = -1;

void config_keys_interrupt() {
    *(KEY_MASK) = 0xF;      // Enable KEY0–KEY3 interrupts
    *(KEY_EDGE) = 0xF;      // Clear any existing edge
}

void key_isr() {
    uint32_t edge = *(KEY_EDGE);

    if (!slap_window_open) {
        *(KEY_EDGE) = 0xF;
        return;
    }

    if (edge & 0x1) {        // KEY0
        slap_winner = 0;
    } else if (edge & 0x8) { // KEY3
        slap_winner = 1;
    }

    if (slap_winner != -1) {
        slap_window_open = 0;  // disable further slaps
    }

    *(KEY_EDGE) = 0xF;
}

void __attribute__((interrupt)) trap_handler(void) {
    uint32_t mcause_val;

    asm volatile ("csrr %0, mcause" : "=r"(mcause_val));
    uint32_t cause = mcause_val & 0xFFF;  // strip MSB

    if (cause == 18) {
        key_isr();
    }
}

void setup_interrupts() {
    // Set mtvec to our trap handler
    asm volatile("la t0, trap_handler\n"
        "csrw mtvec, t0");

    // Enable KEY interrupt (IRQ18)
    asm volatile("li t0, (1 << 18)\n"
        "csrs mie, t0");

    // Enable global interrupts
    asm volatile("li t0, (1 << 3)\n"
        "csrs mstatus, t0");

    config_keys_interrupt();
}

void start_timer(int seconds) {
    int total_cycles = seconds * 50000000; // 50 MHz clock
    timer[0] = 0;
    timer[2] = total_cycles & 0xFFFF;
    timer[3] = (total_cycles >> 16) & 0xFFFF;
    timer[1] = 0b0110;               // Start + continuous
}

void wait_for_timer() {
    while ((timer[0] & 0x1) == 0);
    timer[0] = 0;
}
