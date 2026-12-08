#ifndef LEDS_H
#define LEDS_H
#include <stdint.h>
#define LED_RED 1u
#define LED_YELLOW 2u
#define LED_BLUE 4u
void leds_init(void);
void leds_set(uint8_t mask);
#endif
