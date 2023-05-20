//
// Created by bubenkry on 5/14/23.
//

#ifndef APO_PROJECT_BOARD_H
#define APO_PROJECT_BOARD_H
#include "snake.h"

#define BOARD_HEIGHT 10
#define BOARD_WIDTH 19


extern unsigned char board_values[BOARD_HEIGHT][BOARD_WIDTH];

extern unsigned char background_board[BOARD_HEIGHT][BOARD_WIDTH];
void init_board(int map);
// ID 0: EMPTY
// ID 1: SNAKE
// ID 2: APPLE
// ID 3: TALL GRASS
// ID 4: SHORT GRASS
// ID 5: OBSTACLE

void paste_graphics();

#endif //APO_PROJECT_BOARD_H
