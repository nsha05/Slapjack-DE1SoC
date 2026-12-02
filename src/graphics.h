#ifndef GRAPHICS_H
#define GRAPHICS_H

extern volatile int pixel_buffer_start;
extern short int Buffer1[240][512];
extern short int Buffer2[240][512];

void plot_pixel(int x, int y, short int line_color);
void clear_screen();
void wait_for_vsync();

void draw_start();
void draw_end();
void draw_background();
void draw_cardback();
void draw_player1win();
void draw_player2win();
void draw_tie();
void draw_card_front(const int cardfront[107][75]);

void flip_card_simple(const int cardfront[107][75]);
void flip_card_animation(const int cardback[107][75], const int cardfront[107][75]);
void flip_card_diagonal(const int cardback[107][75], const int cardfront[107][75]);
void flip_card_diagonal_reverse(const int cardback[107][75], const int cardfront[107][75]);
void animate_player1win_banner();

void VGA_text(int x, int y, const char *text);

#endif
