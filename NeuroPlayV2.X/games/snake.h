#ifndef SNAKE_H
#define SNAKE_H

#include <stdint.h>

void snake_init(void);
void snake_process_input(void);
void snake_update(void);
void snake_draw(void);

uint8_t snake_is_game_over(void);
uint8_t snake_is_won(void);

uint16_t snake_get_score(void);
uint16_t snake_get_length(void);
uint8_t snake_get_level(void);
uint16_t snake_get_interval(void);

#endif