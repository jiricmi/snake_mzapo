//
// Created by jiricmi1 on 5/19/23.
//

#include "window_module.h"
#include "graphics.h"
#include "draw_module.h"
#include "draw_tools.h"
#include "signs.h"
#include "periferial_module.h"
#include "settings.h"
#include "game_selector.h"
#include <stdint.h>

#define MENU_ITEMS_COUNT 4

int end_game(uint32_t *knobs, struct player **players, size_t size, unsigned short int loser) {
  draw_end_game();
  display_refresh();
  knob_bounce(knobs);
  while (knob_press(knobs)) {
    *knobs = update_knobs();
  }; // todo: bud vratit do menu vzdy nebo nechat vybrat
  return 0;
}

void show_difficulty(int active_menu_item) {
  basic_window_draw();
  MenuItem menu_items[] = {
      {171, 100, "Easy", 4},
      {171, 150, "Medium", 6},
      {171, 200, "Hard", 4},
      {171, 250, "Extreme", 7}};
  draw_menu_list(menu_items, active_menu_item, 4);
}

void difficulty_control(uint32_t *knobs, struct settings *settings) {
  int active_menu_item = 0;
  while ((*knobs & 0x04000000)==0) {
    *knobs = update_knobs();
    active_menu_item = ((*knobs >> 16) & 0xff >> 4)/4; // dodelat konstatu
    show_difficulty(active_menu_item);
  }
  settings->difficulty = active_menu_item;
}

void draw_menu_list(MenuItem *menu_items, int active_menu_item, int menu_items_count) {
  for (int i = 0; i < menu_items_count; i++) {
    unsigned short int fc = (i==active_menu_item) ? BLACK : WHITE;
    unsigned short int bc = (i==active_menu_item) ? WHITE : BLACK;
    MenuItem m = menu_items[i];
    draw_string(m.x, m.y, m.text, m.textLength, 2, fc, bc);
  }
  display_refresh();
}

void show_gamemode(int active_menu_item) {
  basic_window_draw();
  MenuItem menu_items[] = {
      {171, 100, "SinglePlayer", 12},
      {171, 150, "MultiPlayer", 11},
      {171, 200, "AI", 2},
      {171, 250, "Back", 4}};
  draw_menu_list(menu_items, active_menu_item, 4);
}

void gamemode_control(uint32_t *knobs, struct settings *settings) {
  int active_menu_item = 0;
  while ((*knobs & 0x04000000)==0) {
    *knobs = update_knobs();
    active_menu_item = ((*knobs >> 16) & 0xff >> 4)/4; // dodelat konstatu
    show_gamemode(active_menu_item);
  }
  if (active_menu_item==3) {
    return;
  }
  settings->gamemode = active_menu_item;
  knob_bounce(knobs);
  setup_game(knobs, settings);
}

void show_map(int active_menu_item) {
  basic_window_draw();
  MenuItem menu_items[] = {
      {171, 100, "Classic", 7},
      {171, 150, "Borders", 7},
      {171, 200, "Maze", 4}};
  draw_menu_list(menu_items, active_menu_item, 3);
}

void map_control(uint32_t *knobs, struct settings *settings) {
  int active_menu_item = 0;
  while ((*knobs & 0x04000000)==0) {
    *knobs = update_knobs();
    active_menu_item = ((*knobs >> 16) & 0xff >> 4)/3; // dodelat konstatu
    show_map(active_menu_item);
  }
  settings->map = active_menu_item;
}

void show_main_menu(int active_menu_item) {
  basic_window_draw();
  MenuItem menu_items[] = {
      {171, 100, "PLAY", 4},
      {171, 150, "MAP", 3},
      {171, 200, "DIFFICULTY", 10},
      {171, 250, "EXIT", 4}};
  draw_menu_list(menu_items, active_menu_item, MENU_ITEMS_COUNT);
}

int main_menu_control(uint32_t *knobs) {
  int active_menu_item = 0;
  *knobs = update_knobs();
  knob_bounce(knobs);
  while ((*knobs & 0x04000000)==0) {
    *knobs = update_knobs();
    active_menu_item = ((*knobs >> 16) & 0xff >> 4)/MENU_ITEMS_COUNT; // dodelat konstatu
    show_main_menu(active_menu_item);
  }
  return active_menu_item;
}

void basic_window_draw() {
  draw_background();
  draw_sign(121, 50, 238, 32, snakeSign);
}