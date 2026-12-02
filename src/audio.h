#ifndef AUDIO_H
#define AUDIO_H

#include <stdint.h>

void play_audio(const int32_t *samples, int n, int step, int replicate);
void playslap();
void playwin();

#endif
