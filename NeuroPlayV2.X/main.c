
#include <xc.h>
#include <stdint.h>

#include "drivers/i2c.h"
#include "drivers/oled.h"

#define FCY 16000000UL
#include <libpic30.h>

#pragma config ICS = PGx1
#pragma config FWDTEN = OFF
#pragma config GWRP = OFF
#pragma config GCP = OFF
#pragma config JTAGEN = OFF

#pragma config FNOSC = FRCPLL
#pragma config IESO = OFF
#pragma config POSCMOD = NONE
#pragma config OSCIOFNC = ON
#pragma config FCKSM = CSDCMD

#pragma config I2C1SEL = PRI

// Diagnostic variables accessible through the debugger.
volatile uint8_t oled_detected = 0;
volatile uint8_t detected_address = 0;
volatile uint8_t test_stage = 0;

int main(void)
{
    CLKDIVbits.RCDIV = 0;
    AD1PCFG = 0xFFFF;

    i2c_init();

    __delay_ms(100);

    if (i2c_probe(0x3C))
    {
        detected_address = 0x3C;
        oled_detected = 1;
    }
    else if (i2c_probe(0x3D))
    {
        detected_address = 0x3D;
        oled_detected = 1;
    }

    if (!oled_detected)
    {
        while (1);
    }

    oled_init();

    while (1)
    {
        test_stage = 1;

        oled_fill(0xFF);
        oled_update();

        __delay_ms(1000);

        test_stage = 2;

        oled_clear();
        oled_update();

        __delay_ms(1000);

        test_stage = 3;

        // Verify display boundaries and pixel addressing.
        oled_clear();

        oled_fill_rect(0, 0, 128, 1, OLED_WHITE);
        oled_fill_rect(0, 63, 128, 1, OLED_WHITE);
        oled_fill_rect(0, 0, 1, 64, OLED_WHITE);
        oled_fill_rect(127, 0, 1, 64, OLED_WHITE);

        oled_fill_rect(16, 20, 24, 24, OLED_WHITE);
        oled_fill_rect(52, 20, 24, 24, OLED_WHITE);
        oled_fill_rect(88, 20, 24, 24, OLED_WHITE);

        oled_update();

        __delay_ms(4000);
    }

    return 0;
}
