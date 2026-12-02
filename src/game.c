#include "game.h"

int p1_deck[52], p2_deck[52];
int table_pile[52];
int p1_top = 0, p2_top = 0;
int pile_top = 0;
int flipped_cards[52];

// Flip a card from a deck
int flip_card(int* deck, int* top) {
    return deck[(*top)++];
}

// Add table pile to winner's deck
void add_to_deck(int* deck, int* top, int* source, int* source_top) {
    for (int i = 0; i < *source_top; i++) {
        deck[*top] = source[i];
        (*top)++;
    }
    *source_top = 0;
}

int is_jack(int card_id) {
    return (card_id == 0 || card_id == 1 || card_id == 2 || card_id == 3);
}
