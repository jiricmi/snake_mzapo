//
// Created by jiricmi1 on 5/13/23.
//

#include "player.h"
#include <stdio.h>
#include "snake.h"
#include "board.h"
#include "food.h"
#include "periferial_module.h"
#include "draw_module.h"
#include "draw_tools.h"
#include <stdlib.h>
#include <stdint.h>
#include "path_finding.h"

#define FIRST_PLAYER 16
#define SECOND_PLAYER 0

struct player *malloc_player() {
  struct player *player = (struct player *) malloc(sizeof(struct player));
  if (player==NULL) {
    fprintf(stderr, "Cannot create Player");
    exit(1);
  }
  return player;
}

struct player *create_player(uint32_t *knobs, unsigned short int color, unsigned int x, unsigned int y, int offset) {
  struct player *player = malloc_player();
  player->snake = create_snake(color, x, y);
  player->score = 0;
  player->knob_offset = offset;
  player->prev_knob = (*knobs >> player->knob_offset) & 0xff;
  return player;
}

void add_score(struct player *player) {
  player->score++;
}

void add_bonus(struct player *player) {
  player->score += 10;
}

void remove_player(struct player *player) {
  if (player->snake!=NULL) {
    remove_snake(player->snake);
  }
  free(player);
}

void remove_players(struct player **player, size_t size) {
  for (int i = 0; i < size; i++) {
    remove_player(player[i]);
  }
}

int normalize_direction(int direction) {
  if (direction < 0) {
    return 3;
  } else {
    return direction%4;
  }
}

void check_direction(struct player *player, const unsigned int knobs) {
  unsigned int my_knob = (knobs >> player->knob_offset) & 0xff;
  if (my_knob - player->prev_knob < 4) {
    my_knob = (knobs >> player->knob_offset) & 0xff;
  }
  int new_dir = player->snake->direction;
  if (player->prev_knob <= 255 && player->prev_knob >= 230
      && my_knob >= 0 && my_knob <= 25) {
    new_dir += 1;
  } else if (player->prev_knob >= 0 && player->prev_knob <= 25
      && my_knob <= 255 && my_knob >= 230) {
    new_dir -= 1;
  } else if ((int) (my_knob - player->prev_knob) >= 3) {
    new_dir += 1;
  } else if ((int) (player->prev_knob - my_knob) >= 3) {
    new_dir -= 1;
  }
  player->snake->direction = normalize_direction(new_dir);
  player->prev_knob = (unsigned int) my_knob;
}

void check_directions(struct player **players, size_t size, const unsigned int knobs, int ai) {
  if (ai==0) {
    for (int i = 0; i < size; i++) {
      check_direction(players[i], knobs);
    }
  } else {
    check_direction(players[0], knobs);
    find_best_direction(players[1]);
  }
}

unsigned short int check_snake(struct player *player) {
  struct body_part_t *part = player->snake->head;
  unsigned int x = part->x;
  unsigned int y = part->y;
  direction_func(&x, &y, player->snake->direction);
  if (board_values[y][x]==2) {
    add_score(player);
    add_body_part(player->snake, x, y);
    create_food();
    setLEDtoColor(u16_to_rgb(player->snake->color));
    printf("#%x\n", u16_to_rgb(player->snake->color));
  } else if (board_values[y][x]==1 || board_values[y][x]==5) {
    return 1;
  } else {
    int sum = move_snake(player->snake, x, y);
    remove_tail(sum);
  }
  return 0;
}

unsigned short int check_heads(struct player **players, size_t size) {
  if (players[0]->snake->head->x==players[1]->snake->head->x
      && players[0]->snake->head->y==players[1]->snake->head->y) {
    if (players[0]->snake->size > players[1]->snake->size) {
      return 2;
    } else if (players[0]->snake->size < players[1]->snake->size) {
      return 1;
    } else {
      return 1;
    }
  }
  return 0;
}

unsigned short int check_snakes(struct player **players, size_t size) {
  if (size > 1) {
    int ret = check_heads(players, size);
    if (ret!=0) {
      return ret;
    }
  }

  for (int i = 0; i < size; i++) {
    if (check_snake(players[i])) {
      return i + 1;
    }
  }
  return 0;
}

void remove_tail(int sum) {
  if (sum==-1) {
    fprintf(stderr, "nebyl vyhozen zadny prvek");
  } else {
    int y = sum/19;
    int x = sum - (y*19);
    board_values[y][x] = 0;
  }
}

void draw_player(struct player *player) {
  draw_snake(player->snake);
  printf("score: %ld\n", player->score);
  if (player->knob_offset==FIRST_PLAYER) {
    write_direction_to_led(player->snake->direction);
    draw_board();
  }
}

void draw_players(struct player **players, size_t size) {
  for (int i = 0; i < size; i++) {
    draw_player(players[i]);
  }
  draw_score(players, size);
}
