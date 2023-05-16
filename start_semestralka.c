#define _POSIX_C_SOURCE 200112L

#include <stdlib.h>
#include <stdio.h>
#include "mzapo_parlcd.h"
#include "mzapo_phys.h"
#include "mzapo_regs.h"
#include "snake.h"
#include "graphics.h"
#include "signs.h"
#include "board.h"
#include <time.h>
#include "player.h"
#include "food.h"

// defines
#define LCD_WIDTH 480
#define LCD_HEIGHT 320
#define BLOCK_SIZE 25

unsigned short int *display_buffer;
unsigned char *parlcd_mem_base, *mem_base;

void draw_pixel(int x, int y, const unsigned short int color) {
    if (x>=0 && x<480 && y>=0 && y<320) {
        display_buffer[x+480*y] = color;
    }
}

////////////////////////////////
#include "font_types.h"

font_descriptor_t *fdes;
int scale=4;


int char_width(int ch) {
    int width;
    if (!fdes->width) {
        width = fdes->maxwidth;
    } else {
        width = fdes->width[ch-fdes->firstchar];
    }
    return width;
}

void draw_pixel_big(int x, int y, unsigned short color) {
    int i,j;
    for (i=0; i<scale; i++) {
        for (j=0; j<scale; j++) {
            draw_pixel(x+i, y+j, color);
        }
    }
}


void draw_char(int x, int y, char ch, unsigned short color) {
    int w = char_width(ch);
    const font_bits_t *ptr;
    if ((ch >= fdes->firstchar) && (ch-fdes->firstchar < fdes->size)) {
        if (fdes->offset) {
            ptr = &fdes->bits[fdes->offset[ch-fdes->firstchar]];
        } else {
            int bw = (fdes->maxwidth+15)/16;
            ptr = &fdes->bits[(ch-fdes->firstchar)*bw*fdes->height];
        }
        int i, j;
        for (i=0; i<fdes->height; i++) {
            font_bits_t val = *ptr;
            for (j=0; j<w; j++) {
                if ((val&0x8000)!=0) {
                    draw_pixel_big(x+scale*j, y+scale*i, color);
                }
                val<<=1;
            }
            ptr++;
        }
    }
}

////////////////////////////////




void draw_rect(const unsigned int x, const unsigned int y, const unsigned int size_x, const unsigned int size_y, const unsigned short int color) {
    for(unsigned int i = 0; i < size_x; ++i) {
        for(unsigned int j = 0; j < size_y; ++j) {
            draw_pixel(size_x*x+i, size_y*y+j, color);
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
                    draw_pixel(size*x+i, size*y+j, DARK_BROWN);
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

void draw_sign(const unsigned int x, const unsigned int y, const unsigned int width, const unsigned int height, const unsigned char sign[height][width]) {
    for(unsigned int i = 0; i < width; ++i) {
        for(unsigned int j = 0; j < height; ++j) {
            switch(sign[j][i]) {
                case 1:
                    draw_pixel(x+i, y+j, RED);
                    break;
                case 2:
                    draw_pixel(x+i, y+j, DARK_RED);
                    break;
                case 3:
                    draw_pixel(x+i, y+j, BROWN);
                    break;
                case 4:
                    draw_pixel(x+i, y+j, DARK_GREEN);
                    break;
                case 5:
                    draw_pixel(x+i, y+j, DARK_BROWN);
                    break;
                case 6:
                    draw_pixel(x+i, y+j, LIGHT_BROWN);
                    break;
                case 7:
                    draw_pixel(x+i, y+j, ULTRA_LIGHT_BROWN);
                    break;
                case X:
                    draw_pixel(x+i, y+j, BLACK);
                    break;
                case Y:
                    draw_pixel(x+i, y+j, WHITE);
                    break;
                default:
                    draw_pixel(x+i, y+j, BLACK);
            }
        }
    }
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

void paste_graphics() {
    for (int y = 0; y < 10; y++) {
        for (int x = 0; x < 19; x++) {
            if (board_values[y][x] == 0) {
                board_values[y][x] = background_board[y][x];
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
            if (part->previous->x > part->x) {
                draw_graphics(part->x,part->y, BLOCK_SIZE, snakeTailEast);
            } else if (part->previous->x < part->x) {
                draw_graphics(part->x,part->y, BLOCK_SIZE, snakeTailWest);
            } else if (part->previous->y > part->y) {
                draw_graphics(part->x,part->y, BLOCK_SIZE, snakeTailSouth);
            } else if (part->previous->y < part->y) {
                draw_graphics(part->x,part->y, BLOCK_SIZE, snakeTailNorth);
            }
        } else {
            draw_graphics(part->x,part->y, BLOCK_SIZE, snakeBody);
        }
        part = part->next;
    }
}

void background_init() {
    int ptr = 0;
    for (int i = 0; i < 320 ; i++) {
        for (int j = 0; j < 480 ; j++) {
            if (i < 250) {
                display_buffer[ptr]=GREEN;
            } else {
                display_buffer[ptr]=BLACK;
            }
            ptr++;
        }
    }
}

void display_refresh() {
    parlcd_write_cmd(parlcd_mem_base, 0x2c);
    for(unsigned int y = 0; y < LCD_HEIGHT; ++y) {
        for(unsigned int x=0; x < LCD_WIDTH; ++x) {
            parlcd_write_data(parlcd_mem_base, display_buffer[x+y*LCD_WIDTH]);
        }
    }
}

/* init on start */
void init() {
    // init display
    display_buffer = (unsigned short int *)malloc(LCD_HEIGHT * LCD_WIDTH * 2);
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

void remove_tail(int sum) {
    if(sum == -1) {
        fprintf(stderr, "nebyl vyhozen zadny prvek");
    } else {
        int y = sum/19;
        int x = sum - (y*19);
        board_values[y][x] = 0;
    }
}

void direction_func(unsigned int* x, unsigned int* y, unsigned int direction) {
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
            break;
        default:
            printf("lmao");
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

void write_direction_to_led(unsigned int direction) {
    switch (direction) {
        case 0:
            *(volatile uint32_t*)(mem_base + SPILED_REG_LED_LINE_o) = 0xFF000000;
            break;
        case 1:
            *(volatile uint32_t*)(mem_base + SPILED_REG_LED_LINE_o) = 0x00FF0000;
            break;
        case 2:
            *(volatile uint32_t*)(mem_base + SPILED_REG_LED_LINE_o) = 0x0000FF00;
            break;
        case 3:
            *(volatile uint32_t*)(mem_base + SPILED_REG_LED_LINE_o) = 0x000000FF;
            break;
    }
}

void setLEDtoColor(unsigned int color) {
    *(volatile uint32_t*)(mem_base + SPILED_REG_LED_RGB1_o) = color;
    *(volatile uint32_t*)(mem_base + SPILED_REG_LED_RGB2_o) = color;
}

// int bude slouzit pro ukonceni hry
unsigned short int check_snake(struct player* player) {
    struct body_part_t* part = player->snake->head;
    unsigned int x = part->x;
    unsigned int y = part->y;
    direction_func(&x, &y, player->snake->direction);
    if(board_values[y][x] == 2) {
        add_score(player);
        add_body_part(player->snake, x, y);
        setLEDtoColor(0x00FF0000);
        create_food();
    } else if (board_values[y][x] == 1 || board_values[y][x] == 5) {
        return 1;
    }
    else {
        int sum = move_snake(player->snake, x, y);
        remove_tail(sum);
    }
    return 0;
}

void end_game() {
    draw_rect(0,0, LCD_WIDTH, LCD_HEIGHT, BLACK);
    draw_sign(39, 144, 402, 32, gameOverSign);
    display_refresh();
}

int main(int argc, char *argv[]) {
    // init
    init();
    uint32_t knobs = *(volatile uint32_t*)(mem_base + SPILED_REG_KNOBS_8BIT_o);
    struct timespec loop_delay = {.tv_sec = 0, .tv_nsec = 200 * 1000 * 1000};
    struct player* player = create_player(0, knobs);
	draw_snake(player->snake);
    draw_board();
    draw_sign(15, 268, 194, 32, scoreSign);
    display_refresh();
    while((knobs&0x04000000) == 0) {
        knobs = *(volatile uint32_t*)(mem_base + SPILED_REG_KNOBS_8BIT_o);
        check_direction(player, knobs);
        setLEDtoColor(0x00000000);
        write_direction_to_led(player->snake->direction);
        setLEDtoColor(0x00000000);
        printf("score %ld, shift: %d\n",player->score, player->snake->direction);
         unsigned short int end = check_snake(player);
         if(end == 1) {
             break;
         }
        paste_graphics();
        draw_snake(player->snake);
        draw_board();
        display_refresh();
        clock_nanosleep(CLOCK_MONOTONIC, 0, &loop_delay, NULL);
    }
    printf("KONEC HRY\n");
    end_game();

    //end of main
    //end_main();
}

