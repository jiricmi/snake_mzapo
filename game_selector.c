//
// Created by jiricmi1 on 5/20/23.
//

#include "game_selector.h"
#include "settings.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "draw_module.h"
#include "player.h"
#include "board.h"
#include "periferial_module.h"
#include <time.h>

void setup_singleplayer(uint32_t *knobs, struct settings *settings, struct timespec *loop_delay) {
  struct player *player = create_player(0, knobs);
  draw_player(player);
  knob_bounce(knobs);
  printf("start\n");
  while ((*knobs & 0x04000000)==0) {
    *knobs = update_knobs();
    check_direction(player, *knobs);
    unsigned short int end = check_snake(player);
    if (end==1) {
      printf("lmaon\n");
      break;
    }
    paste_graphics();
    draw_player(player);
    display_refresh();
    clock_nanosleep(CLOCK_MONOTONIC, 0, loop_delay, NULL);
  }
  printf("konec\n"); // dodelat konec
  free(player);

}

void setup_multiplayer(uint32_t *knobs, struct settings *settings, struct timespec *loop_delay) {
  struct player *player = create_player(0, knobs);
  struct player *player2 = create_player(1, knobs);
  draw_player(player);
  draw_player(player2);
  knob_bounce(knobs);
  printf("start\n");
  while ((*knobs & 0x04000000)==0) {
    *knobs = update_knobs();
    check_direction(player, *knobs);
    check_direction(player2, *knobs);
    unsigned short int end = check_snake(player);
    unsigned short int end2 = check_snake(player2);
    if (end==1 || end2==1) {
      printf("lmaon\n");
      break;
    }
    paste_graphics();
    draw_player(player);
    draw_player(player2);
    display_refresh();
    clock_nanosleep(CLOCK_MONOTONIC, 0, loop_delay, NULL);
  }
  printf("konec\n"); // dodelat konec
  free(player);
  free(player2);

}

void setup_ai(struct settings *settings, struct timespec *loop_delay) {

}

int get_delay(struct settings *settings) {
  switch (settings->difficulty) {
  case 0:return 800;
  case 1:return 500;
  case 2:return 300;
  case 3:return 100;
  default:fprintf(stderr, "Error: Invalid difficulty\n");
    exit(1);
  }
}

void setup_game(uint32_t *knobs, struct settings *settings) {
  struct timespec loop_delay = {.tv_sec = 0, .tv_nsec = get_delay(settings)*1000000};
  background_init(1);
  init_board(settings->map);
  switch (settings->gamemode) {
  case 0:setup_singleplayer(knobs, settings, &loop_delay);
    break;
  case 1:setup_multiplayer(knobs, settings, &loop_delay);
    break;
  case 2:setup_ai(settings, &loop_delay);
    break;
  default:fprintf(stderr, "Error: Invalid gamemode\n");
    exit(1);
  }
}
