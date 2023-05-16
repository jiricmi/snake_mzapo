//
// Created by jiricmi1 on 5/13/23.
//
#include "food.h"
#include "board.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>


void create_food() {
    unsigned int free_x[BOARD_WIDTH * BOARD_HEIGHT];
    unsigned int free_y[BOARD_HEIGHT * BOARD_WIDTH];
    size_t array_size = 0;
    for(int i = 0; i < BOARD_HEIGHT; ++i) {
        for(int j = 0; j < BOARD_WIDTH; ++j) {
            if(board_values[i][j] == 0) {
                free_x[array_size] = j;
                free_y[array_size] = i;
                ++array_size;
            }
        }
    }
    srand(time(NULL));
    int random_number = rand() % array_size;
    board_values[free_y[random_number]][free_x[random_number]] = 2;
}