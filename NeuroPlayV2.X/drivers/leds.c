#include <xc.h>
#include "leds.h"

void leds_set(uint8_t mask)
{
    LATBbits.LATB15 = (mask & LED_RED) != 0;
    LATBbits.LATB14 = (mask & LED_YELLOW) != 0;
    LATBbits.LATB13 = (mask & LED_BLUE) != 0;
}

void leds_init(void)
{
    AD1PCFG |= (1u << 9) | (1u << 10) | (1u << 11);
    leds_set(0);
    TRISBbits.TRISB15 = 0;
    TRISBbits.TRISB14 = 0;
    TRISBbits.TRISB13 = 0;
}
