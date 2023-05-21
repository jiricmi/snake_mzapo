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
#include "graphics.h"
#include "window_module.h"

int get_delay(struct settings *settings) {
  switch (settings->difficulty) {
  case 0:return 500;
  case 1:return 200;
  case 2:return 100;
  case 3:return 50;
  default:fprintf(stderr, "Error: Invalid difficulty\n");
    exit(1);
  }
}

int game_run(uint32_t *knobs, struct settings *settings, struct player **players, size_t size) {
  struct timespec loop_delay = {.tv_sec = 0, .tv_nsec = get_delay(settings)*1000000};
  printf("kreslim hrace\n");
  draw_players(players, size);
  knob_bounce(knobs);
  printf("start\n");
  unsigned short int end = 0;
  while (knob_press(knobs)) {
    *knobs = update_knobs();
    check_directions(players, size, *knobs);
    end = check_snakes(players, size);
    if (end > 0) {
      printf("Hrac %d zemrel\n", end);
      break;
    }
    paste_graphics();
    draw_players(players, size);
    display_refresh();
    clock_nanosleep(CLOCK_MONOTONIC, 0, &loop_delay, NULL);
    setLEDtoColor(0x00000000);
  }
  printf("konec\n");
  return end_game(knobs, players, size, end);
}

void setup_singleplayer(uint32_t *knobs, struct settings *settings) {
  printf("jsem v singleplayeru\n");
  const size_t players_size = 1;
  struct player *players[players_size];
  printf("vyrabim hrace\n");
  players[0] = create_player(knobs, MAGENTA, 8, 5, FIRST_PLAYER_OFFSET);
  printf("zapinam hru\n");
  game_run(knobs, settings, players, players_size);
  //remove_players(players, players_size);
}

//  draw_player(player);
//  knob_bounce(knobs);
//  printf("start\n");
//  while ((*knobs & 0x04000000)==0) {
//    *knobs = update_knobs();
//    check_direction(player, *knobs);
//    unsigned short int end = check_snake(player);
//    if (end==1) {
//      printf("lmaon\n");
//      break;
//    }
//    paste_graphics();
//    draw_player(player);
//    display_refresh();
//    clock_nanosleep(CLOCK_MONOTONIC, 0, loop_delay, NULL);
//  }
//  printf("konec\n"); // dodelat konec
//  free(player);
//}

void setup_multiplayer(uint32_t *knobs, struct settings *settings) {
  const size_t players_size = 2;
  struct player *players[players_size];
  players[0] = create_player(knobs, MAGENTA, 8, 5, FIRST_PLAYER_OFFSET);
  players[1] = create_player(knobs, CYAN, 8, 3, SECOND_PLAYER_OFFSET);
  game_run(knobs, settings, players, players_size);
  remove_players(players, players_size);

//  struct player *player = create_player(knobs, MAGENTA, 8, 5, FIRST_PLAYER_OFFSET);
//  struct player *player2 = create_player(knobs, CYAN, 8, 3, SECOND_PLAYER_OFFSET);
//  draw_player(player);
//  draw_player(player2);
//  knob_bounce(knobs);
//  printf("start\n");
//  while ((*knobs & 0x04000000)==0) {
//    *knobs = update_knobs();
//    check_direction(player, *knobs);
//    check_direction(player2, *knobs);
//    unsigned short int end = check_snake(player);
//    unsigned short int end2 = check_snake(player2);
//    if (end==1 || end2==1) {
//      printf("lmaon\n");
//      break;
//    }
//    paste_graphics();
//    draw_player(player);
//    draw_player(player2);
//    display_refresh();
//    clock_nanosleep(CLOCK_MONOTONIC, 0, loop_delay, NULL);
//  }
//  printf("konec\n"); // dodelat konec
//  free(player);
  //free(player2);

}

void setup_ai(struct settings *settings) {

}

void setup_game(uint32_t *knobs, struct settings *settings) {
  printf("jsem v setupu\n");
  background_init(1);
  init_board(settings->map);
  printf("initnul jsem board");
  switch (settings->gamemode) {
  case 0:setup_singleplayer(knobs, settings);
    break;
  case 1:setup_multiplayer(knobs, settings);
    break;
  case 2:setup_ai(settings);
    break;
  default:fprintf(stderr, "Error: Invalid gamemode\n");
    exit(1);
  }
}
