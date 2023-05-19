//
// Created by jiricmi1 on 5/13/23.
//

#ifndef APO_PROJECT_PLAYER_H
#define APO_PROJECT_PLAYER_H
#include "snake.h"

struct player {
    struct snake_t* snake;
    long int score;
    short int knob_offset;
    unsigned int prev_knob;
};

struct player* create_player(const unsigned char number, const unsigned int knobs);
void add_score(struct player* player);
void add_bonus(struct player* player);
void check_direction(struct player* player ,const unsigned int knobs);
unsigned short int check_snake(struct player* player);
void remove_tail(int sum);
#endif //APO_PROJECT_PLAYER_H

