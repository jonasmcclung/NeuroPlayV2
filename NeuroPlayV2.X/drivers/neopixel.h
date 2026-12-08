#ifndef NEOPIXEL_H
#define NEOPIXEL_H

#include <stdint.h>

void neopixel_init(void);
void neopixel_set_rgb(uint8_t red, uint8_t green, uint8_t blue);
void neopixel_off(void);

#endif
