#include "hw.h"
#include "graphics.h"
#include "assets/cards.h"
#include "assets/screens.h"

volatile int pixel_buffer_start;
short int Buffer1[240][512];      // 240 rows, 512 (320 + padding) columns
short int Buffer2[240][512];

void draw_start () {
    int a, b;
    for (a = 0; a < 320; a++) {
        for (b = 0; b < 240; b++) {
            plot_pixel (a, b, intro[b][a]);
        }
    }
}

void draw_end () {
    int a, b;
    for (a = 0; a < 320; a++) {
        for (b = 0; b < 240; b++) {
            plot_pixel (a, b, pokerrtable[b][a]);
        }
    }
}

void draw_background () {
    int a, b;
    for (a = 0; a < 320; a++) {
        for (b = 0; b < 240; b++) {
            plot_pixel (a, b, poker_table[b][a]);
        }
    }
}

void draw_cardback () {
    int a, b;
    int offset_x = (320 - 75) / 2; // 122
    int offset_y = (240 - 107) / 2; // 66

    for (a = 0; a < 75; a++) {
        for (b = 0; b < 107; b++) {
            plot_pixel(a + offset_x, b + offset_y, cardback[b][a]);
        }
    }
}

void draw_player1win () {
    int a, b;
    int offset_y = 100; // 66

    for (a = 0; a < 320; a++) {
        for (b = 0; b < 50; b++) {
            plot_pixel(a, b + offset_y, player1win[b][a]);
        }
    }
}

void draw_player2win () {
    int a, b;
    int offset_y = 100; // 66

    for (a = 0; a < 320; a++) {
        for (b = 0; b < 50; b++) {
            plot_pixel(a, b + offset_y, player2win[b][a]);
        }
    }
}

void draw_tie () {
    int a, b;
    int offset_y = 100; // 66

    for (a = 0; a < 320; a++) {
        for (b = 0; b < 50; b++) {
            plot_pixel(a, b + offset_y, tie[b][a]);
        }
    }
}


void clear_screen() {
    int y, x;
    for (x = 0; x < 320; x++) {
        for (y = 0; y < 240; y++) {
        plot_pixel(x, y, 0x94B2);
        }
    }
}

void plot_pixel(int x, int y, short int line_color) {
    volatile short int *one_pixel_address;
    one_pixel_address = pixel_buffer_start + (y << 10) + (x << 1);
    *one_pixel_address = line_color;
}

void wait_for_vsync() {
    volatile int *pixel_ctrl_ptr = (int *)0xFF203020;
    int status;
    *pixel_ctrl_ptr = 1;
    status = *(pixel_ctrl_ptr + 3);
    while ((status & 0x1) != 0) {
        status = *(pixel_ctrl_ptr + 3);
    }
}

void flip_card_diagonal(const int cardback[107][75], const int cardfront[107][75]) {
   int offset_x = (320 - 75) / 2;
    int offset_y = (240 - 107) / 2;

    int w = 75;
    int h = 107;

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            plot_pixel(offset_x + x, offset_y + y, cardback[y][x]);
        }
    }
    wait_for_vsync();
    pixel_buffer_start = *(int *)(0xFF203020 + 4);

    for (int d = 0; d < w + h - 1; d++) {
        // Copy previous frame fully to avoid tearing 
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                int screen_x = offset_x + x;
                int screen_y = offset_y + y;

                // If this pixel is on or before the current diagonal, show front
                if (x + y <= d) {
                    plot_pixel(screen_x, screen_y, cardfront[y][x]);
                } else {
                    plot_pixel(screen_x, screen_y, cardback[y][x]);
                }
            }
        }

        wait_for_vsync();
        pixel_buffer_start = *(int *)(0xFF203020 + 4);  // update to back buffer
    }
}

void flip_card_diagonal_reverse(const int cardback[107][75], const int cardfront[107][75]) {
    int offset_x = (320 - 75) / 2;
    int offset_y = (240 - 107) / 2;

    int w = 75;
    int h = 107;

    // Draw full cardback initially
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            plot_pixel(offset_x + x, offset_y + y, cardback[y][x]);
        }
    }
    wait_for_vsync();
    pixel_buffer_start = *(int *)(0xFF203020 + 4);

    // Bottom-left to top-right: reverse the sweep direction
    for (int d = 0; d < w + h - 1; d++) {
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                int screen_x = offset_x + x;
                int screen_y = offset_y + y;

                // Flip condition: reverse diagonal
                if ((w - 1 - x) + y <= d) {
                    plot_pixel(screen_x, screen_y, cardfront[y][x]);
                } else {
                    plot_pixel(screen_x, screen_y, cardback[y][x]);
                }
            }
        }

        wait_for_vsync();
        pixel_buffer_start = *(int *)(0xFF203020 + 4);
    }
}

void animate_player1win_banner() {
    int banner_width = 320;
    int banner_height = 50;
    int offset_y = 100;
    
    for (int x_offset = -banner_width; x_offset <= 320; x_offset += 4) {
        // Step 1: Clear previous position
        for (int a = 0; a < banner_width; a++) {
            for (int b = 0; b < banner_height; b++) {
                int screen_x = a + x_offset - 4;  // previous position
                int screen_y = b + offset_y;

                if (screen_x >= 0 && screen_x < 320)
                    plot_pixel(screen_x, screen_y, 0); // black pixel
            }
        }

        // Step 2: Draw banner at new position
        for (int a = 0; a < banner_width; a++) {
            for (int b = 0; b < banner_height; b++) {
                int screen_x = a + x_offset;
                int screen_y = b + offset_y;

                if (screen_x >= 0 && screen_x < 320)
                    plot_pixel(screen_x, screen_y, player1win[b][a]);
            }
        }

        wait_for_vsync();  
    }
}


void flip_card_simple(const int cardfront[107][75]) {
    int center_x = 320 / 2;
    int center_y = 240 / 2;
    int card_width = 75;
    int card_height = 107;

    // Clear card area to white
    for (int y = 0; y < card_height; y++) {
        for (int x = 0; x < card_width; x++) {
            int screen_x = center_x - (card_width / 2) + x;
            int screen_y = center_y - (card_height / 2) + y;
            plot_pixel(screen_x, screen_y, 0xFFFF);  // white background
        }
    }

    wait_for_vsync();  // prevent tearing

    // Draw card front
    for (int y = 0; y < card_height; y++) {
        for (int x = 0; x < card_width; x++) {
            int screen_x = center_x - (card_width / 2) + x;
            int screen_y = center_y - (card_height / 2) + y;
            plot_pixel(screen_x, screen_y, cardfront[y][x]);
        }
    }
}


void flip_card_animation(const int cardback[107][75], const int cardfront[107][75]) {
    int center_x = 320 / 2;
    int center_y = 240 / 2;
    int card_width = 75;
    int card_height = 107;

    // Shrinking phase – white instead of cardback
    for (int w = card_width; w > 0; w -= 5) {
        int half_width = w / 2;
        for (int x = 0; x < w; x++) {
            for (int y = 0; y < card_height; y += 2) {
                int screen_x = center_x - half_width + x;
                int screen_y = center_y - (card_height / 2) + y;
                plot_pixel(screen_x, screen_y, 0xFFFF);  // white
            }
        }
        if (w % 10 == 0) wait_for_vsync();
    }

    // Expanding phase – show the card front
    for (int w = 5; w <= card_width; w += 5) {
        int half_width = w / 2;
        for (int x = 0; x < w; x++) {
            for (int y = 0; y < card_height; y += 2) {
                int src_x = (x * card_width) / w;
                int screen_x = center_x - half_width + x;
                int screen_y = center_y - (card_height / 2) + y;
                plot_pixel(screen_x, screen_y, cardfront[y][src_x]);
            }
        }
        if (w % 10 == 0) wait_for_vsync();
    }
}


void draw_card_front(const int cardfront[107][75]) {
    int offset_x = (320 - 75) / 2;
    int offset_y = (240 - 107) / 2;

    for (int a = 0; a < 75; a++) {
        for (int b = 0; b < 107; b++) {
            plot_pixel(a + offset_x, b + offset_y, cardfront[b][a]);
        }
    }
}

void VGA_text(int x, int y, const char *text) {
    volatile char *char_ptr = VGA_CHAR_BUFFER + (y << 7) + x;  // y * 128 + x
    while (*text) {
        *char_ptr++ = *text++;
    }
}
