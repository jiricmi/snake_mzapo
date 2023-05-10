#define _POSIX_C_SOURCE 200112L

// defines
#define LCD_WIDTH 480
#define LCD_HEIGTH 320
#define BLACK 0x0000
#define BLUE 0x001F
#define RED 0xF800
#define GREEN 0x07E0
#define CYAN 0x07FF
#define MAGENTA 0xF81F
#define YELLOW 0xFFE0
#define WHITE 0xFFFF
#define LCD_CENTER_X 240
#define LCD_CENTER_Y 160

#include <stdlib.h>
#include <stdio.h>
#include "mzapo_parlcd.h"
#include "mzapo_phys.h"
#include "mzapo_regs.h"
#include "snake.h"
unsigned short int *display_buffer;
unsigned char *parlcd_mem_base, *mem_base;
unsigned short board_values[10][19] = {
        {5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5},
        {5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5,0,5},
        {5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5,0,5},
        {5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5},
        {5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5},
        {5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5},
        {5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5},
        {5,0,0,5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5},
        {5,0,0,5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5},
        {5,5,5,5,5,5,5,5,5,5,5,5,5,0,5,5,5,5,5}
};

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
            draw_pixel(x+i, y+j, color);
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
            if (board_values[y][x] == 5)
                draw_rect(25*x, 25*y, 25, GREEN);
        }
    }
}


void draw_snake(struct snake_t* snake) {
	struct body_part_t* part = snake->head;
	for (int i = 0; i < snake->size; i++) {
		draw_rect(25*part->x, 25*part->y, 25, snake->color);
		part = part->next;
	}
}

int main(int argc, char *argv[]) {
    // init
    init();
    struct snake_t* snake = create_snake_first(); 
	draw_snake(snake);
    draw_board();
    display_refresh();

    //end of main
    //end_main();
}

