//
// Created by jiricmi1 on 5/21/23.
//

#include "path_finding.h"
#include <limits.h>
#include "board.h"
#include "player.h"
#include "snake.h"
#include <math.h>
#include "food.h"
#include <stdio.h>

int no_collision(int x_new, int y_new) {
  if (board_values[y_new][x_new]==0 || board_values[y_new][x_new]==2) {
    return 1;
  }
  return 0;
}

void find_best_direction(struct player *player) {
  int dir = player->snake->direction;
  int dirs[3] = {dir, (dir + 1)%4, (dir + 3)%4};
  int best_dir = dir;
  float best_distance = 9999999;
  for (int i = 0; i < 3; ++i) {
    unsigned int new_x = player->snake->head->x;
    unsigned int new_y = player->snake->head->y;
    direction_func(&new_x, &new_y, dirs[i]);
    printf("food: %d, %d, new %d %d\n", food[0], food[1], new_x, new_y);
    double distance = sqrt(pow((double) new_x - food[0], 2) + pow((double) new_y - food[1], 2));
    printf("distance: %f\n", distance);
    if (distance < best_distance && no_collision(new_x, new_y)) {
      printf("test");
      best_distance = distance;
      best_dir = dirs[i];
    }
  }
  printf("best dir: %d\n", best_dir);
  player->snake->direction = best_dir;
}


