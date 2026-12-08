#ifndef BUZZER_H
#define BUZZER_H

#include <stdint.h>

void buzzer_init(void);
void buzzer_play(uint16_t frequency_hz, uint16_t duration_ms);
void buzzer_stop(void);

#endif
