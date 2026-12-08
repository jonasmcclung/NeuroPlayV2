#ifndef BUTTONS_H
#define BUTTONS_H
#include <stdint.h>
#define BUTTON_RED 1u
#define BUTTON_YELLOW 2u
#define BUTTON_BLUE 4u
void buttons_init(void);
void buttons_poll(void);
uint8_t buttons_read(void);
uint8_t buttons_raw(void);
#endif
