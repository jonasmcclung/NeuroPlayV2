#ifndef MENU_H
#define MENU_H

#include <stdint.h>

typedef enum
{
    MENU_SNAKE = 0,
    MENU_STOP_THE_WATCH,
    MENU_MEMORY_GAME,
    MENU_HARDWARE_TEST,
    MENU_REACTION,
    MENU_QUICKDRAW,
    MENU_DIRECTIONAL,
    MENU_GAME_COUNT
} MenuGame;

void menu_init(void);
void menu_update(void);
void menu_draw(void);

MenuGame menu_get_selected(void);

void menu_draw_unavailable(MenuGame game);

#endif