#ifndef INPUT_H
#define INPUT_H

extern volatile int slap_window_open;
extern volatile int slap_winner;

void setup_interrupts();
void config_keys_interrupt();
void start_timer(int seconds);
void wait_for_timer();

#endif
