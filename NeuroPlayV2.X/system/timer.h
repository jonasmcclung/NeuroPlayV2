#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

void timer_init(void);

uint32_t timer_millis(void);

uint32_t timer_elapsed(uint32_t start_time);

uint8_t timer_expired(uint32_t start_time,
                      uint32_t interval_ms);

#endif