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
#include "draw_module.h"
#include "periferial_module.h"
#include "draw_tools.h"
#include "window_module.h"
#include "settings.h"

/* init on start */
void init() {
  // init display
  display_buffer = (unsigned short int *) malloc(LCD_HEIGHT*LCD_WIDTH*2);
  parlcd_mem_base = map_phys_address(PARLCD_REG_BASE_PHYS, PARLCD_REG_SIZE, 0);
  if (parlcd_mem_base==NULL) {
    fprintf(stderr, "Cannot map phys lcd\n");
    exit(1);
  }
  // init knobs
  mem_base = map_phys_address(SPILED_REG_BASE_PHYS, SPILED_REG_SIZE, 0);
  if (mem_base==NULL) {
    fprintf(stderr, "Cannot map phys");
    exit(1);
  }
  parlcd_hx8357_init(parlcd_mem_base);
  display_refresh();
}

//int main(int argc, char *argv[]) {
//    // init
//    init();
//    uint32_t knobs = *(volatile uint32_t*)(mem_base + SPILED_REG_KNOBS_8BIT_o);
//    struct timespec loop_delay = {.tv_sec = 0, .tv_nsec = 200 * 1000 * 1000};
//    struct player* player = create_player(0, knobs);
//    background_init(0);
//    int active_menu_item = 0;
//
//    while(((knobs&0x04000000) == 0)) {
//        knobs = *(volatile uint32_t*)(mem_base + SPILED_REG_KNOBS_8BIT_o);
//        main_menu(active_menu_item);
//    }
//
//    clock_nanosleep(CLOCK_MONOTONIC, 0, &loop_delay, NULL);
//    knobs = *(volatile uint32_t*)(mem_base + SPILED_REG_KNOBS_8BIT_o);
//    background_init(1);
//    draw_snake(player->snake);
//    draw_board();
//    draw_score(player->score);
//
//    while((knobs&0x04000000) == 0) {
//        knobs = *(volatile uint32_t*)(mem_base + SPILED_REG_KNOBS_8BIT_o);
//        check_direction(player, knobs);
//        setLEDtoColor(0x00000000);
//        write_direction_to_led(player->snake->direction);
//        setLEDtoColor(0x00000000);
//        printf("score %ld, shift: %d\n",player->score, player->snake->direction);
//
//         unsigned short int end = check_snake(player);
//         if(end == 1) {
//             break;
//         }
//        paste_graphics();
//        draw_snake(player->snake);
//        draw_board();
//        draw_score(player->score);
//        display_refresh();
//        clock_nanosleep(CLOCK_MONOTONIC, 0, &loop_delay, NULL);
//    }
//    printf("KONEC HRY\n");
//    end_game();
//}


int main(int argc, char *argv[]) {
  init();
  struct settings *settings = create_settings();
  uint32_t knobs = update_knobs();
  while (1) {
    int selected = main_menu_control(&knobs);
    knob_bounce(&knobs);
    printf("selected: %d\n", selected);
    switch (selected) {
    case 0:gamemode_control(&knobs, settings);
      break;
    case 1:map_control(&knobs, settings);
      break;
    case 2:difficulty_control(&knobs, settings);
      break;
    case 3:free_settings(settings);
      return 0;
    }
    print_settings(settings);
  }
  return 0;
}

