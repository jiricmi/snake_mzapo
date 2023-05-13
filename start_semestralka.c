#define _POSIX_C_SOURCE 200112L

#include <stdlib.h>
#include <stdio.h>
#include "mzapo_parlcd.h"
#include "mzapo_phys.h"
#include "mzapo_regs.h"
#include "snake.h"
#include "graphics.h"
#include <time.h>

// defines
#define LCD_WIDTH 480
#define LCD_HEIGTH 320

#define LCD_CENTER_X 240
#define LCD_CENTER_Y 160
#define BLOCK_SIZE 25

unsigned short int *display_buffer;
unsigned char *parlcd_mem_base, *mem_base;
unsigned char board_values[10][19] = {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
};
unsigned char background_board[10][19] = {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,3,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,3,0,0},
        {0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
};
// ID 0: EMPTY
// ID 1: SNAKE
// ID 2: APPLE
// ID 3: GRASS
// ID 4: HEAD

unsigned int direction = 0; // 0-west 1-south 2-east 3-north

void background_init() {
    int c = 0;
    int ptr = 0;
    for (int i = 0; i < 320 ; i++) {
        for (int j = 0; j < 480 ; j++) {
            c = 0;
            display_buffer[ptr]=c;
            ptr++;
        }
    }
}

void display_refresh() {
    parlcd_write_cmd(parlcd_mem_base, 0x2c);
    for(unsigned int y = 0; y < LCD_HEIGTH; ++y) {
        for(unsigned int x=0; x < LCD_WIDTH; ++x) {
            parlcd_write_data(parlcd_mem_base, display_buffer[x+y*LCD_WIDTH]);
        }
    }
}

void draw_pixel(int x, int y, const unsigned short int color) {
    if (x>=0 && x<480 && y>=0 && y<320) {
        display_buffer[x+480*y] = color;
    }
}

void draw_rect(const unsigned int x, const unsigned int y, const unsigned int size,const unsigned short int color) {
    for(unsigned int i = 0; i < size; ++i) {
        for(unsigned int j = 0; j < size; ++j) {
            draw_pixel(size*x+i, size*y+j, color);
        }
    }
}
void draw_graphics(const unsigned int x, const unsigned int y, const unsigned int size, const unsigned char graphics[25][25]) {
    for(unsigned int i = 0; i < size; ++i) {
        for(unsigned int j = 0; j < size; ++j) {
            switch(graphics[j][i]) {
                case 1:
                    draw_pixel(size*x+i, size*y+j, RED);
                    break;
                case 2:
                    draw_pixel(size*x+i, size*y+j, DARK_RED);
                    break;
                case 3:
                    draw_pixel(size*x+i, size*y+j, BROWN);
                    break;
                case 4:
                    draw_pixel(size*x+i, size*y+j, DARK_GREEN);
                    break;
                case 5:
                    draw_pixel(size*x+i, size*y+j, BROWN);
                    break;
                case 6:
                    draw_pixel(size*x+i, size*y+j, LIGHT_BROWN);
                    break;
                case 7:
                    draw_pixel(size*x+i, size*y+j, ULTRA_LIGHT_BROWN);
                    break;
                case X:
                    draw_pixel(size*x+i, size*y+j, BLACK);
                    break;
                case Y:
                    draw_pixel(size*x+i, size*y+j, WHITE);
                    break;
                default:
                    draw_pixel(size*x+i, size*y+j, GREEN);
            }
        }
    }
}


/* init on start */
void init() {
    // init display
    display_buffer = (unsigned short int *)malloc(LCD_HEIGTH * LCD_WIDTH * 2);
    parlcd_mem_base = map_phys_address(PARLCD_REG_BASE_PHYS, PARLCD_REG_SIZE, 0);
    if (parlcd_mem_base == NULL) {
        fprintf(stderr, "Cannot map phys lcd\n");
        exit(1);
    }
    // init knobs
    mem_base = map_phys_address(SPILED_REG_BASE_PHYS, SPILED_REG_SIZE, 0);
    if(mem_base == NULL) {
        fprintf(stderr, "Cannot map phys");
        exit(1);
    }
    parlcd_hx8357_init(parlcd_mem_base);
    background_init();
    display_refresh();
}

/* End of main program
 * it is for free all memory and exit program*/
void end_main() {
    free(display_buffer);
    exit(0);
}
void draw_board() {
    for (int y = 0; y < 10; y++) {
        for (int x = 0; x < 19; x++) {
            switch(board_values[y][x]) {
                case 1:
                    draw_graphics(x,y, BLOCK_SIZE, snakeBody);
                    break;
                case 2:
                    draw_graphics(x,y, BLOCK_SIZE, appleGraphics);
                    break;
                case 3:
                    draw_graphics(x,y, BLOCK_SIZE, grassGraphics);
                    break;
                case 4:
                    switch(direction) {
                        case 0:
                            draw_graphics(x,y, BLOCK_SIZE, snakeHeadWest);
                            break;
                        case 1:
                            draw_graphics(x,y, BLOCK_SIZE, snakeHeadSouth);
                            break;
                        case 2:
                            draw_graphics(x,y, BLOCK_SIZE, snakeHeadEast);
                            break;
                        case 3:
                            draw_graphics(x,y, BLOCK_SIZE, snakeHeadNorth);
                            break;
                    }
                    break;
                default:
                    draw_rect(x, y, BLOCK_SIZE, GREEN);
            }
        }
    }
}

void draw_part(const unsigned int x, const unsigned int y) {
    board_values[y][x] = 1;
}

void draw_head(const unsigned int x, const unsigned int y) {
    board_values[y][x] = 4;
}

void draw_snake(struct snake_t* snake) {
    struct body_part_t* part = snake->head;
    draw_head(part->x, part->y);
    part = part->next;
    while(part != NULL){
        draw_part(part->x, part->y);
        part = part->next;
    }
}

void remove_tail(int sum) {
    if(sum == -1) {
        fprintf(stderr, "nebyl vyhozen zadny prvek");
    } else {
        int y = sum/19;
        int x = sum - (y*19);
        board_values[y][x] = 0;
    }
}

void direction_func(int* x, int* y) {
    switch(direction) {
        case 0:
            *x += 1;
            break;
        case 1:
            *y += 1;
            break;
        case 2:
            *x -= 1;
            break;
        case 3:
            *y -= 1;
    }
    if(*x == -1) {
        *x = 18;
    }
    if(*y == -1) {
        *y = 9;
    }
    *x = (*x)%19;
    *y = (*y)%10;
}

void paste_graphics() {
    for (int y = 0; y < 10; y++) {
        for (int x = 0; x < 19; x++) {
            if (board_values[y][x] == 0) {
                board_values[y][x] = background_board[y][x];
            }
        }
    }
}

int main(int argc, char *argv[]) {
    // init
    init();
    uint32_t knobs = 0;
    struct timespec loop_delay = {.tv_sec = 0, .tv_nsec = 200 * 1000 * 1000};
    struct snake_t* snake = create_snake_first();
    draw_snake(snake);
    draw_board();
    display_refresh();
    int x = 9;
    int y = 5;
    while((knobs&0x04000000) == 0) {
        knobs = *(volatile uint32_t*)(mem_base + SPILED_REG_KNOBS_8BIT_o);
        direction = ((((knobs>>16)&0xff)) / 4) % 4 ;
        printf("shift: %d, x: %d y: %d\n", direction, x, y);
        int sum = move_snake(snake, x, y);
        remove_tail(sum);
        paste_graphics();
        draw_snake(snake);
        draw_board();
        display_refresh();
        direction_func(&x, &y);
        clock_nanosleep(CLOCK_MONOTONIC, 0, &loop_delay, NULL);
    }

    //end of main
    //end_main();
}

