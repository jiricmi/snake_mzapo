#define _POSIX_C_SOURCE 200112L

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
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

font_descriptor_t *fdes = &font_rom8x16;

int char_width(int ch) {
    int width;
    if (!fdes->width) {
        width = fdes->maxwidth;
    } else {
        width = fdes->width[ch-fdes->firstchar];
    }
    return width;
}

void draw_pixel_big(int x, int y, unsigned int scale, unsigned short color) {
    int i,j;
    for (i=0; i<scale; i++) {
        for (j=0; j<scale; j++) {
            draw_pixel(x+i, y+j, color);
        }
    }
}

void draw_char(int x, int y, char ch, unsigned int scale, unsigned short color) {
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
                    draw_pixel_big(x+scale*j, y+scale*i, scale, color);
                }
                val<<=1;
            }
            ptr++;
        }
    }
}

void draw_string(int x, int y, char *text, unsigned int size, unsigned int scale, unsigned short color, unsigned short background_color) {
    int width_sum = 0;
    for (int i = 0; i < size; i++) {
        width_sum += char_width(text[i - 1]) * scale;
    }
    for(unsigned int i = x - 10; i < (x + width_sum + 7); ++i) {
        for(unsigned int j = y - 3; j < (y + 16 * scale); ++j) {
            draw_pixel(i, j, background_color);
        }
    }

    int isFirst = 0;
    for (int i = 0; i < size; i++) {
        if (isFirst != 0) {
            draw_char(x + (char_width(text[i - 1]) * scale * i), y, text[i], scale, color);
        } else {
            draw_char(x, y, text[i], scale, color);
            isFirst = 1;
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

void end_game() {
    draw_rect(0,0, LCD_WIDTH, LCD_HEIGHT, BLACK);
    draw_sign(39, 144, 402, 32, gameOverSign);
    display_refresh();
}

void main_menu(int active_menu_item) {
    draw_sign(121, 50, 238, 32, snakeSign);
    switch (active_menu_item) {
        case 0:
            draw_string(171, 100, "GAMEMODE", 8, 2, BLACK, WHITE);
            draw_string(171, 150, "MAP", 3, 2, WHITE, BLACK);
            draw_string(171, 200, "PLAY", 4, 2, WHITE, BLACK);
            break;
        case 1:
            draw_string(171, 100, "GAMEMODE", 8, 2, WHITE, BLACK);
            draw_string(171, 150, "MAP", 3, 2, BLACK, WHITE);
            draw_string(171, 200, "PLAY", 4, 2, WHITE, BLACK);
            break;
        case 2:
            draw_string(171, 100, "GAMEMODE", 8, 2, WHITE, BLACK);
            draw_string(171, 150, "MAP", 3, 2, WHITE, BLACK);
            draw_string(171, 200, "PLAY", 4, 2, BLACK, WHITE);
            break;
    }

    display_refresh();
}

int main(int argc, char *argv[]) {
    // init
    init();
    uint32_t knobs = *(volatile uint32_t*)(mem_base + SPILED_REG_KNOBS_8BIT_o);
    struct timespec loop_delay = {.tv_sec = 0, .tv_nsec = 200 * 1000 * 1000};
    struct player* player = create_player(0, knobs);
    background_init(0);
    int active_menu_item = 0;

    while(((knobs&0x04000000) == 0)) {
        knobs = *(volatile uint32_t*)(mem_base + SPILED_REG_KNOBS_8BIT_o);
        main_menu(active_menu_item);
    }

    clock_nanosleep(CLOCK_MONOTONIC, 0, &loop_delay, NULL);
    knobs = *(volatile uint32_t*)(mem_base + SPILED_REG_KNOBS_8BIT_o);
    background_init(1);
    draw_snake(player->snake);
    draw_board();
    draw_score(player->score);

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
        draw_score(player->score);
        display_refresh();
        clock_nanosleep(CLOCK_MONOTONIC, 0, &loop_delay, NULL);
    }
    printf("KONEC HRY\n");
    end_game();

    //end of main
    //end_main();
}

