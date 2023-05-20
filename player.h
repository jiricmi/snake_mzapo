//
// Created by jiricmi1 on 5/13/23.
//

#ifndef APO_PROJECT_PLAYER_H
#define APO_PROJECT_PLAYER_H
#include "snake.h"
#include <stdint.h>
struct player {
  struct snake_t *snake;
  long int score;
  int knob_offset;
  unsigned int prev_knob;
};
struct player *malloc_player();
struct player *create_player(int number, uint32_t *knobs);
void add_score(struct player *player);
void add_bonus(struct player *player);
void check_direction(struct player *player, const unsigned int knobs);
unsigned short int check_snake(struct player *player);
void remove_tail(int sum);
void draw_player(struct player *player);
#endif //APO_PROJECT_PLAYER_H

