#ifndef NEUROPLAY_H
#define NEUROPLAY_H

#include <stdint.h>

typedef enum
{
    NEUROPLAY_STATE_MENU = 0,
    NEUROPLAY_STATE_SNAKE,
    NEUROPLAY_STATE_UNAVAILABLE,
    NEUROPLAY_STATE_HARDWARE_TEST,
    NEUROPLAY_STATE_MEMORY,
    NEUROPLAY_STATE_REACTION,
    NEUROPLAY_STATE_QUICKDRAW,
    NEUROPLAY_STATE_DIRECTIONAL
} NeuroPlayState;

void neuroplay_init(void);
void neuroplay_update(uint16_t delta_ms);

NeuroPlayState neuroplay_get_state(void);

#endif
