#include <xc.h>
#include <stdint.h>

#include "drivers/joystick.h"
#include "drivers/i2c.h"

#include "system/graphics.h"
#include "system/timer.h"
#include "system/neuroplay.h"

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

// Primary I2C1 interface:
// SCL: RB8, physical pin 17
// SDA: RB9, physical pin 18
#pragma config I2C1SEL = PRI

#define INPUT_INTERVAL_MS 10UL
#define MAX_UPDATE_DELTA_MS 1000UL

volatile uint32_t system_time_ms = 0;
volatile uint32_t application_updates = 0;
volatile uint16_t last_delta_ms = 0;


int main(void)
{
    uint32_t now;
    uint32_t last_update;
    uint32_t elapsed;

    CLKDIVbits.RCDIV = 0;

    // Default analog-capable pins to digital operation.
    // joystick_init() selectively enables AN0 and AN1.
    AD1PCFG = 0xFFFF;

    joystick_init();
    i2c_init();
    gfx_init();

    // Button debouncing and long-press detection require
    // the system clock before the application begins.
    timer_init();

    neuroplay_init();

    last_update = timer_millis();

    while (1)
    {
        now = timer_millis();

        system_time_ms = now;

        // Unsigned subtraction remains valid across
        // the 32-bit system timer rollover.
        elapsed = now - last_update;

        if (elapsed >= INPUT_INTERVAL_MS)
        {
            last_update = now;

            // Bound unusually large delays before passing
            // elapsed time through the 16-bit update API.
            if (elapsed > MAX_UPDATE_DELTA_MS)
            {
                elapsed = MAX_UPDATE_DELTA_MS;
            }

            last_delta_ms = (uint16_t)elapsed;

            neuroplay_update(last_delta_ms);

            application_updates++;
        }
    }

    return 0;
}