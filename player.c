//
// Created by jiricmi1 on 5/13/23.
//

#include "player.h"
#include <stdio.h>
#include "snake.h"

struct player* malloc_player() {
    struct player* player = (struct player*) malloc(sizeof(struct player));
    if(player == NULL) {
        fprintf(stderr, "Cannot create Player");
        exit(1);
    }
    return player;
}


struct player* create_player(const unsigned char number) {
    if(number >= 2) {
        fprintf(stderr, "Player: parameter out of border\n");
        exit(1);
    }
    struct player* player = malloc_player();
    player->snake = (number == 0) ? create_snake(0xF81F) : create_snake(0xFFE0);
    player->score = 0;
    player->knob_offset = (number == 0) ? 16 : 8;
    return player;
}

void add_score(struct player* player) {
    player->score++;
}

void add_bonus(struct player* player) {
    player->score += 10;
}

void remove_player(struct player* player) {
    remove_snake(player->snake);
    free(player);
}

