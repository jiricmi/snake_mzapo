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
};

struct player* create_player(const unsigned char number);
void add_score(struct player* player);
void add_bonus(struct player* player);

#endif //APO_PROJECT_PLAYER_H

