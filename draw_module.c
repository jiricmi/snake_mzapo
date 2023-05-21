//
// Created by jiricmi1 on 5/19/23.
//

#include "draw_module.h"
#include "graphics.h"
#include <stdio.h>
#include <string.h>
#include "draw_tools.h"
#include "board.h"
#include "snake.h"
#include "periferial_module.h"
#include "signs.h"

void draw_score(int score) {
    for(unsigned int i = 0; i < 480; ++i) {
        for(unsigned int j = 250; j < 320; ++j) {
            draw_pixel(i, j, BLACK);
        }
    }
    char buffer[20];
    snprintf(buffer, 20, "%d", score);
    draw_string(0, 290, "SCORE", 5, 2, WHITE, 0);
    draw_string(125, 265, buffer, strlen(buffer), 4, WHITE, 0);
}

void draw_board() {
    for (int y = 0; y < 10; y++) {
        for (int x = 0; x < 19; x++) {
            switch(board_values[y][x]) {
                case 1:
                    break;
                case 2:
                    draw_graphics(x,y, BLOCK_SIZE, appleGraphics);
                    break;
                case 3:
                    draw_graphics(x,y, BLOCK_SIZE, tallGrassGraphics);
                    break;
                case 4:
                    draw_graphics(x,y, BLOCK_SIZE, shortGrassGraphics);
                    break;
                case 5:
                    draw_graphics(x,y, BLOCK_SIZE, holeGraphics);
                    break;
                default:
                    draw_rect(x, y, BLOCK_SIZE, BLOCK_SIZE, GREEN);
            }
        }
    }
}

void draw_snake(struct snake_t* snake) {
    struct body_part_t* part = snake->head;
    unsigned int direction = snake->direction;
    board_values[part->y][part->x] = 1;
    switch(direction) {
        case 0:
            draw_graphics(part->x,part->y, BLOCK_SIZE, snakeHeadWest);
            break;
        case 1:
            draw_graphics(part->x,part->y, BLOCK_SIZE, snakeHeadSouth);
            break;
        case 2:
            draw_graphics(part->x,part->y, BLOCK_SIZE, snakeHeadEast);
            break;
        case 3:
            draw_graphics(part->x,part->y, BLOCK_SIZE, snakeHeadNorth);
            break;
    }
    part = part->next;
    while(part != NULL){
        board_values[part->y][part->x] = 1;
        if (part->next == NULL) {
          if (part->previous==NULL) {
          }
          if (part->previous->x > part->x) {
            draw_graphics(part->x, part->y, BLOCK_SIZE, snakeTailEast);
          } else if (part->previous->x < part->x) {
            draw_graphics(part->x, part->y, BLOCK_SIZE, snakeTailWest);
          } else if (part->previous->y > part->y) {
            draw_graphics(part->x, part->y, BLOCK_SIZE, snakeTailSouth);
          } else if (part->previous->y < part->y) {
            draw_graphics(part->x, part->y, BLOCK_SIZE, snakeTailNorth);
          }
          break;
        } else {
          draw_graphics(part->x, part->y, BLOCK_SIZE, snakeBody);
          part = part->next;
        }
    }
}

// todo: dodelat lepe
void draw_end_game() {
    draw_rect(0,0, LCD_WIDTH, LCD_HEIGHT, BLACK);
    draw_sign(39, 144, 402, 32, gameOverSign);
}


void background_init(int game_background) {
    int ptr = 0;
    for (int i = 0; i < 320 ; i++) {
        for (int j = 0; j < 480 ; j++) {
            if (game_background == 1) {
                if (i < 250) {
                    display_buffer[ptr]=GREEN;
                } else {
                    display_buffer[ptr]=BLACK;
                }
            } else {
                display_buffer[ptr]=BLACK;
            }
            ptr++;
        }
    }
}

void draw_background() {
  draw_rect(0,0, LCD_WIDTH, LCD_HEIGHT, BLACK);
}