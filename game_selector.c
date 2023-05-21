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

int game_run(uint32_t *knobs, struct settings *settings, struct player **players, size_t size, int ai) {
  struct timespec loop_delay = {.tv_sec = 0, .tv_nsec = get_delay(settings)*1000000};
  draw_players(players, size);
  knob_bounce(knobs);
  unsigned short int end = 0;
  while (knob_press(knobs)) {
    *knobs = update_knobs();
    check_directions(players, size, *knobs, ai);
    end = check_snakes(players, size);
    if (end > 0) {
      break;
    }
    draw_players(players, size);
    display_refresh();
    clock_nanosleep(CLOCK_MONOTONIC, 0, &loop_delay, NULL);
    setLEDtoColor(0x00000000);
  }
  return end_game(knobs, players, size, end);
}

int setup_singleplayer(uint32_t *knobs, struct settings *settings) {
  const size_t players_size = 1;
  struct player *players[players_size];
  players[0] = create_player(knobs, LIGHT_BROWN, 8, 5, FIRST_PLAYER_OFFSET);
  int res = game_run(knobs, settings, players, players_size, 0);
  remove_players(players, players_size);
  return res;
}

int setup_multiplayer(uint32_t *knobs, struct settings *settings) {
  const size_t players_size = 2;
  struct player *players[players_size];
  players[0] = create_player(knobs, RED, 8, 5, FIRST_PLAYER_OFFSET);
  players[1] = create_player(knobs, BLUE, 8, 3, SECOND_PLAYER_OFFSET);
  int res = game_run(knobs, settings, players, players_size, 0);
  remove_players(players, players_size);
  return res;
}

int setup_ai(uint32_t *knobs, struct settings *settings) {
  const size_t players_size = 2;
  struct player *players[players_size];
  players[0] = create_player(knobs, RED, 8, 5, FIRST_PLAYER_OFFSET);
  players[1] = create_player(knobs, BLUE, 8, 3, SECOND_PLAYER_OFFSET);
  int res = game_run(knobs, settings, players, players_size, 1);
  remove_players(players, players_size);
  return res;
}

void setup_game(uint32_t *knobs, struct settings *settings) {
  while (1) {
    background_init(1);
    init_board(settings->map);
    int res;
    switch (settings->gamemode) {
    case 0: res = setup_singleplayer(knobs, settings);
      break;
    case 1:res = setup_multiplayer(knobs, settings);
      break;
    case 2:res = setup_ai(knobs, settings);
      break;
    default:fprintf(stderr, "Error: Invalid gamemode\n");
      exit(1);
    }
    if (res==0)
      break;
  }
}
