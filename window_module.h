//
// Created by jiricmi1 on 5/19/23.
//

#ifndef APO_PROJECT_WINDOW_MODULE_H
#define APO_PROJECT_WINDOW_MODULE_H
#include "mzapo_parlcd.h"
#include "settings.h"
typedef struct MenuItem {
    int x;
    int y;
    char* text;
    int textLength;
} MenuItem;

void end_game();
int main_menu_controll(uint32_t* knobs);
void gamemode_control(uint32_t* knobs, struct settings* settings);

#endif //APO_PROJECT_WINDOW_MODULE_H
