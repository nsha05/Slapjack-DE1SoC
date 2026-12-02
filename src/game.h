#ifndef GAME_H
#define GAME_H

// FSM States
#define INTRO             0
#define WAIT_START        1
#define P1_FLIP           2
#define P2_FLIP           3
#define P1_ANIM           4
#define P2_ANIM           5
#define JACK_DETECTED     6
#define WINNER_1          7
#define WINNER_2          8
#define GIVE_CARDS        9
#define END_GAME          10
#define WAIT_SLAP         11

extern int p1_deck[52], p2_deck[52];
extern int table_pile[52];
extern int p1_top, p2_top;
extern int pile_top;
extern int flipped_cards[52];

int flip_card(int* deck, int* top);
void add_to_deck(int* deck, int* top, int* source, int* source_top);
int is_jack(int card_id);

#endif
