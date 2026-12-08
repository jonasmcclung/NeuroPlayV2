#ifndef SNAKE_APP_H
#define SNAKE_APP_H

#include <stdint.h>

typedef enum
{
    SNAKE_STATE_START,
    SNAKE_STATE_PLAYING,
    SNAKE_STATE_PAUSED,
    SNAKE_STATE_GAME_OVER,
    SNAKE_STATE_VICTORY
} SnakeAppState;

void snake_app_init(void);

void snake_app_update(uint16_t delta_ms,
                      uint8_t button_pressed);

SnakeAppState snake_app_get_state(void);

uint16_t snake_app_get_high_score(void);

#endif