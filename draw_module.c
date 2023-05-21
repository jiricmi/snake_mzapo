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
#include "player.h"

void draw_score(struct player **players, size_t size) {
    for(unsigned int i = 0; i < 480; ++i) {
        for(unsigned int j = 250; j < 320; ++j) {
            draw_pixel(i, j, BLACK);
        }
    }
    char player_one_buffer[5];
    char player_two_buffer[5];
    snprintf(player_one_buffer, 5, "%ld", players[0]->score);
    draw_string(25, 265, "SCORE", 5, 4, WHITE , 0);
    draw_string(250, 265, player_one_buffer, strlen(player_one_buffer), 4, players[0]->snake->color , 0);
    if (size > 1) {
        draw_string(300, 265, ":", 1, 4, WHITE , 0);
        snprintf(player_two_buffer, 5, "%ld", players[1]->score);
        draw_string(350, 265, player_two_buffer, strlen(player_two_buffer), 4, players[1]->snake->color , 0);
    }
}

void draw_board() {
    paste_graphics();
    for (int y = 0; y < 10; y++) {
        for (int x = 0; x < 19; x++) {
            switch(board_values[y][x]) {
                case 1:
                    break;
                case 2:
                    draw_graphics(x,y, BLOCK_SIZE, appleGraphics, BLACK);
                    break;
                case 3:
                    draw_graphics(x,y, BLOCK_SIZE, tallGrassGraphics, BLACK);
                    break;
                case 4:
                    draw_graphics(x,y, BLOCK_SIZE, shortGrassGraphics, BLACK);
                    break;
                case 5:
                    draw_graphics(x,y, BLOCK_SIZE, holeGraphics, BLACK);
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
            draw_graphics(part->x,part->y, BLOCK_SIZE, snakeHeadWest, snake->color);
            break;
        case 1:
            draw_graphics(part->x,part->y, BLOCK_SIZE, snakeHeadSouth, snake->color);
            break;
        case 2:
            draw_graphics(part->x,part->y, BLOCK_SIZE, snakeHeadEast, snake->color);
            break;
        case 3:
            draw_graphics(part->x,part->y, BLOCK_SIZE, snakeHeadNorth, snake->color);
            break;
    }
    part = part->next;
    while(part != NULL){
        board_values[part->y][part->x] = 1;
        if (part->next == NULL) {
          if (part->previous->x > part->x) {
            draw_graphics(part->x, part->y, BLOCK_SIZE, snakeTailEast, snake->color);
          } else if (part->previous->x < part->x) {
            draw_graphics(part->x, part->y, BLOCK_SIZE, snakeTailWest, snake->color);
          } else if (part->previous->y > part->y) {
            draw_graphics(part->x, part->y, BLOCK_SIZE, snakeTailSouth, snake->color);
          } else if (part->previous->y < part->y) {
            draw_graphics(part->x, part->y, BLOCK_SIZE, snakeTailNorth, snake->color);
          }
          break;
        } else {
          draw_graphics(part->x, part->y, BLOCK_SIZE, snakeBody, snake->color);
          part = part->next;
        }
    }
}

void draw_end_game(struct player **players, size_t size) {
    draw_rect(0,0, LCD_WIDTH, LCD_HEIGHT, BLACK);
    draw_sign(39, 50, 402, 32, gameOverSign);
    char player_one_buffer[5];
    char player_two_buffer[5];
    if (size < 2) {
        snprintf(player_one_buffer, 5, "%ld", players[0]->score);
        draw_string(220, 100, player_one_buffer, strlen(player_one_buffer), 4, WHITE , 0);
    } else {
        draw_string(225, 100, ":", 1, 4, WHITE , 0);
        snprintf(player_one_buffer, 5, "%ld", players[0]->score);
        draw_string(175, 100, player_one_buffer, strlen(player_one_buffer), 4, players[0]->snake->color , 0);
        snprintf(player_two_buffer, 5, "%ld", players[1]->score);
        draw_string(275, 100, player_two_buffer, strlen(player_two_buffer), 4, players[1]->snake->color , 0);
    }
    draw_string(50, 270, "MENU", 4, 3, 0 , RED);
    draw_string(280, 270, "RESTART", 7, 3, 0 , BLUE);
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