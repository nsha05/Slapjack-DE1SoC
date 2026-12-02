#include "hw.h"
#include "audio.h"
#include "assets/sounds.h"

struct audio_interface {
    volatile unsigned int control;
    volatile unsigned char read_available;
    volatile unsigned char read_left;
    volatile unsigned char write_available;
    volatile unsigned char write_left;
    volatile unsigned int left_data;
    volatile unsigned int right_data;
};

static struct audio_interface *const audio = (struct audio_interface *)AUDIO_BASE;

void play_audio(const int32_t *samples, int n, int step, int replicate) {
    int i;
    // Clear output FIFOs and resume conversion
    audio->control = 0x8;
    audio->control = 0x0;
    for (i = 0; i < n; i += step) {
        for (int r = 0; r < replicate; r++) {
            while (audio->write_available == 0);
            audio->left_data = samples[i];
            audio->right_data = samples[i];
        }
    }
}

void playslap() {
    play_audio(slap_samples, SLAP_NUM_SAMPLES, 1, 1);
}

void playwin() {
    play_audio(win_samples, WIN_NUM_SAMPLES, 1, 1);
}
