#include <xc.h>
#include "buttons.h"
#include "../system/timer.h"

#define DEBOUNCE_MS 20UL
static uint8_t stable, candidate;
static uint32_t changed[3];

uint8_t buttons_raw(void)
{
    // External 10k pull-ups; switches connect inputs to ground.
    return (PORTAbits.RA2 ? 0u : BUTTON_RED) |
           (PORTAbits.RA3 ? 0u : BUTTON_YELLOW) |
           (PORTBbits.RB4 ? 0u : BUTTON_BLUE);
}

void buttons_init(void)
{
    TRISAbits.TRISA2 = 1;
    TRISAbits.TRISA3 = 1;
    TRISBbits.TRISB4 = 1;
    stable = candidate = 0;
}

void buttons_poll(void)
{
    uint8_t raw = buttons_raw();
    uint8_t i, mask;
    uint32_t now = timer_millis();

    for (i = 0; i < 3; i++)
    {
        mask = 1u << i;
        if ((raw ^ candidate) & mask)
        {
            candidate ^= mask;
            changed[i] = now;
        }
        else if (((candidate ^ stable) & mask) &&
                 now - changed[i] >= DEBOUNCE_MS)
        {
            stable ^= mask;
        }
    }
}

uint8_t buttons_read(void)
{
    return stable;
}
