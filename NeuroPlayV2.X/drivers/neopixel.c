#include <xc.h>
#include "neopixel.h"

#define FCY 16000000UL
#include <libpic30.h>

#define NEOPIXEL_GRB 0
#define BRIGHTNESS_SHIFT 2

void neopixel_set_rgb(uint8_t red, uint8_t green, uint8_t blue)
{
    uint16_t high;
    uint16_t low;
    uint16_t count = 24;

    red >>= BRIGHTNESS_SHIFT;
    green >>= BRIGHTNESS_SHIFT;
    blue >>= BRIGHTNESS_SHIFT;

#if NEOPIXEL_GRB
    high = green;
    low = ((uint16_t)red << 8) | blue;
#else
    high = red;
    low = ((uint16_t)green << 8) | blue;
#endif

    // 20 instruction cycles per bit at 16 MHz; mask interrupts during transmission.
    __asm__ volatile (
        "disi #600\n\t"
        "1:\n\t"
        "bset _LATB, #7\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "btss %0, #7\n\t"
        "bclr _LATB, #7\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "bclr _LATB, #7\n\t"
        "sl %1, %1\n\t"
        "rlc %0, %0\n\t"
        "dec %2, %2\n\t"
        "nop\n\t"
        "nop\n\t"
        "bra nz, 1b\n\t"
        "disi #0\n\t"
        : "+&r" (high), "+&r" (low), "+&r" (count)
        :
        : "cc", "memory"
    );

    // Low interval latches the transmitted color.
    __delay_us(300);
}

void neopixel_off(void)
{
    neopixel_set_rgb(0, 0, 0);
}

void neopixel_init(void)
{
    LATBbits.LATB7 = 0;
    TRISBbits.TRISB7 = 0;
    __delay_us(300);
    neopixel_off();
}
