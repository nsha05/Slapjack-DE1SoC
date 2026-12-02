#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "hw.h"
#include "game.h"
#include "input.h"
#include "audio.h"
#include "graphics.h"
#include "assets/cards.h"

volatile int game_state = INTRO;

int p1_score = 0;
int p2_score = 0;

int main() {
	srand(time(NULL));
	
	int has_flipped = 0;
	int flip_pending_p1 = 1;
	int flip_pending_p2 = 1;
	int current_card_index = 0;
	int jack_processed = 0;
	
	

	
	int shuffled_deck[52];
	int deck_top = 0;
	
	for (int i = 0; i < 52; i++) {
    	shuffled_deck[i] = i;
	}

	// Fisher-Yates shuffle
	for (int i = 52; i > 0; i--) {
    	int j = rand() % (i + 1);
    	int temp = shuffled_deck[i];
   	    shuffled_deck[i] = shuffled_deck[j];
    	shuffled_deck[j] = temp;
	}

    setup_interrupts();


	volatile int *interval_timer_ptr = (int *)TIMER_BASE; // interal timer base address
    volatile int *pixel_ctrl_ptr = (int *)0xFF203020;


    /* set the interval timer period for scrolling the ADC reads */
    int counter = 10000000;  // 1/(100 MHz) x (10000000) = 100 msec, 10Hz
    *(interval_timer_ptr + 0x2) = (counter & 0xFFFF);
    *(interval_timer_ptr + 0x3) = (counter >> 16) & 0xFFFF;
    /* start interval timer, enable its interrupts */
    *(interval_timer_ptr + 1) = 0b1011;  // STOP = 0, START = 1, CONT = 1, ITO = 1

    
    /* set front pixel buffer to Buffer 1 */
    *(pixel_ctrl_ptr + 1) = (int)&Buffer1;  // first store the address in the  back buffer
    /* now, swap the front/back buffers, to set the front buffer location */
    wait_for_vsync();
    /* initialize a pointer to the pixel buffer, used by drawing functions */
    pixel_buffer_start = *(pixel_ctrl_ptr);
    clear_screen();  // pixel_buffer_start points to the pixel buffer

    /* set back pixel buffer to Buffer 2 */
    *(pixel_ctrl_ptr + 1) = (int)&Buffer2;
    pixel_buffer_start = *(pixel_ctrl_ptr + 1);  // we draw on the back buffer
    clear_screen();  // pixel_buffer_start points to the pixel buffer
   
    for (int i = 0; i < 52; i++) {
        p1_deck[i] = (i == 10) ? 1 : 0; // put Jack at position 10
        p2_deck[i] = 0;
    }

    while (1) {
		
        switch (game_state) {
			case INTRO:
				draw_start();
				 if (*key & 0x1) { // KEY0 pressed

                    playslap();
                    
                    start_timer(3);
    			    wait_for_timer();

					draw_background();
                    game_state = WAIT_START;
                }
				break;
			case WAIT_START:
				draw_background();
				draw_cardback();
				game_state = P1_FLIP;
				break;

            case P1_FLIP:
    			*led = 0b10;
    			start_timer(3);
    			wait_for_timer();

    			table_pile[pile_top++] = flip_card(p1_deck, &p1_top);
    			*led = 0b100;
				
				// TEMPORARY FOR 12 CARDS
				
				if (deck_top > 0 && (
    				shuffled_deck[deck_top - 1] == 0 ||
    				shuffled_deck[deck_top - 1] == 1 ||
    				shuffled_deck[deck_top - 1] == 2 ||
    				shuffled_deck[deck_top - 1] == 3)) {

    				game_state = JACK_DETECTED;
    				jack_processed = 1;  // mark that we've seen this Jack
				} else {
    				flip_pending_p1 = 1;
    				game_state = P1_ANIM;
				}
				
				// --------------------------------------
    			break;
			case P1_ANIM:
    			if (flip_pending_p1) {
        			draw_cardback();
					
        			if (deck_top < 52) {
            			current_card_index = shuffled_deck[deck_top++];
        			} else {
            			current_card_index = 0;
        			}
					
        			flip_card_simple(all_cards[current_card_index]);
					flipped_cards[pile_top - 1] = current_card_index;
        			flip_pending_p1 = 0;
    			} else {
        			draw_card_front(all_cards[current_card_index]);
        			if (deck_top >= 52) {
						
						
            			game_state = END_GAME;
                        draw_end();
						if(p1_score > p2_score){
							draw_player1win();
						} else if ( p2_score > p1_score){
							draw_player2win();
						} else {
    						draw_tie();
						}
        			} else {
            			game_state = P2_FLIP;
        			}
    			}
    		break;

           case P2_FLIP:
    			*led = 0b1000;
    			start_timer(3);
    			wait_for_timer();

    			table_pile[pile_top++] = flip_card(p2_deck, &p2_top);
    			*led = 0b100;
				
				if (deck_top > 0 && (
    				shuffled_deck[deck_top - 1] == 0 ||
    				shuffled_deck[deck_top - 1] == 1 ||
    				shuffled_deck[deck_top - 1] == 2 ||
    				shuffled_deck[deck_top - 1] == 3)) {

    				game_state = JACK_DETECTED;
					jack_processed = 1;
				} else {
						flip_pending_p2 = 1;
						game_state = P2_ANIM;
				}	

    		break;
				
			case P2_ANIM:
    			if (flip_pending_p2) {
        			draw_cardback();
        			
						if (deck_top < 52) {
    						current_card_index = shuffled_deck[deck_top++];
						} else {
    						current_card_index = 0; // fallback (deck empty)
						}
					
        			flip_card_simple(all_cards[current_card_index]);
        			flipped_cards[pile_top - 1] = current_card_index;
					flip_pending_p2 = 0;
    			} else {
        			draw_card_front(all_cards[current_card_index]);
        			if (deck_top >= 52) {
							
            				game_state = END_GAME;
                            draw_end();
						if(p1_score > p2_score){
							draw_player1win();
						} else if ( p2_score > p1_score){
							draw_player2win();
						} else {
    						draw_tie();
						}
						
        				} else {
            				game_state = P1_FLIP;
        			}
    			}
    		break;


            case JACK_DETECTED:
				
                *led = 0x200;  // LED9 ON
                start_timer(3); // 3s slap window
                slap_winner = -1;
				
                slap_window_open = 1;  // enable interrupts to register slaps
                game_state = WAIT_SLAP;

                break;
            case WAIT_SLAP:
                
                if (slap_winner != -1) {
                    playslap();

                    game_state = (slap_winner == 0) ? WINNER_1 : WINNER_2;
                    clear_screen();
                    draw_background();
                }

            break;

            case WINNER_1:

    			*led = (slap_winner == 0) ? 0x1 : (slap_winner == 1) ? 0x2 : 0x0;
    			if (slap_winner == -1) slap_winner = 1;

    			draw_player1win();  // Show the win screen immediately
				if (*key & 0x4) {
					if (deck_top < 52) {
            			deck_top++;
        			}
        			while (*key & 0x4);  // debounce
        			jack_processed = 0;
					draw_background();
        			game_state = WAIT_START;
					p1_score++;
    			}

    			
    		break;

            
                break;
			 
			case WINNER_2:
               
				*led = (slap_winner == 0) ? 0x1 : (slap_winner == 1) ? 0x2 : 0x0;
    			if (slap_winner == -1) slap_winner = 1;

    			draw_player2win();
				
				if (*key & 0x4) {
					if (deck_top < 52) {
            			deck_top++;
        			}
        			while (*key & 0x4);  // debounce
        			jack_processed = 0;
					draw_background();
					p2_score++;
        			game_state = WAIT_START;
    			}
				
                break;

            case GIVE_CARDS:
				
				
				break;
				
				

            case END_GAME:
			draw_end();
				
				if(p1_score > p2_score){
				draw_player1win();
				} else if ( p2_score > p1_score){
				draw_player2win();
				} else {
    			draw_tie();
				}
        	
            *led = 0x3FF;
				while (1);
            break;
				
        }
		
		wait_for_vsync();  // swap front and back buffers on VGA vertical sync
        pixel_buffer_start = *(pixel_ctrl_ptr + 1);  // new back buffer
    }

    return 0;
}
