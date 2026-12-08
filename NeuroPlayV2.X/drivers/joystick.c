#include <xc.h>
#include "joystick.h"
#include "../system/timer.h"

#define FCY 16000000UL
#include <libpic30.h>

static uint8_t button_stable = 0;
static uint8_t button_candidate = 0;

static uint8_t short_press_event = 0;
static uint8_t long_press_event = 0;
static uint8_t long_press_triggered = 0;

static uint32_t candidate_time = 0;
static uint32_t press_start_time = 0;


void joystick_init(void)
{
    // VERT: RA0 / AN0 / Physical pin 2
    TRISAbits.TRISA0 = 1;
    AD1PCFGbits.PCFG0 = 0;

    // HORZ: RA1 / AN1 / Physical pin 3
    TRISAbits.TRISA1 = 1;
    AD1PCFGbits.PCFG1 = 0;

    // SEL: RB5 / Physical pin 14
    // External 10k pull-up provides active-low operation.
    TRISBbits.TRISB5 = 1;
    CNPU2bits.CN27PUE = 1;

    AD1CON1 = 0;
    AD1CON2 = 0;
    AD1CON3 = 0;
    AD1CHS = 0;
    AD1CSSL = 0;

    // Manual sampling and conversion allow independent
    // readings from the two joystick potentiometers.
    AD1CON1bits.SSRC = 0;
    AD1CON1bits.ASAM = 0;

    AD1CON3bits.ADCS = 7;

    AD1CON1bits.ADON = 1;

    button_stable = 0;
    button_candidate = 0;

    short_press_event = 0;
    long_press_event = 0;
    long_press_triggered = 0;

    candidate_time = 0;
    press_start_time = 0;
}


static uint16_t adc_read(uint8_t channel)
{
    AD1CHSbits.CH0SA = channel;

    AD1CON1bits.SAMP = 1;

    // Allow the ADC sample-and-hold capacitor to settle
    // after switching between analog channels.
    __delay_us(20);

    AD1CON1bits.SAMP = 0;

    while (!AD1CON1bits.DONE);

    return ADC1BUF0;
}


uint16_t joystick_read_x(void)
{
    return adc_read(1);
}


uint16_t joystick_read_y(void)
{
    return adc_read(0);
}


uint8_t joystick_read_button(void)
{
    // SEL is active-low: pressing connects RB5 to ground.
    return !PORTBbits.RB5;
}


JoystickDirection joystick_get_direction(void)
{
    int16_t x = (int16_t)joystick_read_x();
    int16_t y = (int16_t)joystick_read_y();

    int16_t dx = x - JOY_X_CENTER;
    int16_t dy = y - JOY_Y_CENTER;

    int16_t abs_x = (dx < 0) ? -dx : dx;
    int16_t abs_y = (dy < 0) ? -dy : dy;

    // Ignore small deviations around the measured resting
    // position to prevent unintended character movement.
    if (abs_x <= JOY_DEADZONE &&
        abs_y <= JOY_DEADZONE)
    {
        return JOY_CENTER;
    }

    // Select the dominant axis so diagonal movement
    // produces a single cardinal direction.
    if (abs_x > abs_y)
    {
        // Calibration established that higher horizontal
        // ADC values correspond to leftward movement.
        if (dx > 0)
            return JOY_LEFT;
        else
            return JOY_RIGHT;
    }
    else
    {
        if (dy > 0)
            return JOY_UP;
        else
            return JOY_DOWN;
    }
}


void joystick_poll_button(void)
{
    uint8_t raw;
    uint32_t now;
    uint32_t hold_duration;

    raw = joystick_read_button();
    now = timer_millis();

    // Restart the debounce interval whenever the raw
    // signal changes. Hardware timestamps keep debounce
    // timing independent of application update frequency.
    if (raw != button_candidate)
    {
        button_candidate = raw;
        candidate_time = now;
    }

    if (button_candidate != button_stable &&
        (now - candidate_time) >= JOY_DEBOUNCE_MS)
    {
        button_stable = button_candidate;

        if (button_stable)
        {
            // Use the beginning of the accepted transition
            // so debounce time is included in hold duration.
            press_start_time = candidate_time;
            long_press_triggered = 0;
        }
        else
        {
            // Measure the press up to the beginning of
            // the accepted release, excluding release bounce.
            hold_duration = candidate_time -
                            press_start_time;

            // A long press must never also generate
            // a short-press event when released.
            if (!long_press_triggered)
            {
                if (hold_duration >= JOY_LONG_PRESS_MS)
                {
                    long_press_event = 1;
                    long_press_triggered = 1;
                }
                else
                {
                    short_press_event = 1;
                }
            }
        }
    }

    // Generate the long-press event while the button
    // remains held, rather than waiting for its release.
    if (button_stable &&
        button_candidate &&
        !long_press_triggered)
    {
        if ((now - press_start_time) >=
            JOY_LONG_PRESS_MS)
        {
            long_press_event = 1;
            long_press_triggered = 1;
        }
    }
}


uint8_t joystick_button_pressed(void)
{
    uint8_t event = short_press_event;

    // Consume the event so a single physical press
    // cannot trigger multiple application transitions.
    short_press_event = 0;

    return event;
}


uint8_t joystick_button_long_pressed(void)
{
    uint8_t event = long_press_event;

    long_press_event = 0;

    return event;
}


uint8_t joystick_button_held(void)
{
    return button_stable;
}


uint32_t joystick_button_hold_time(void)
{
    if (!button_stable)
        return 0;

    // Freeze the duration during a possible release
    // until the debounce interval confirms that release.
    if (!button_candidate)
        return candidate_time - press_start_time;

    return timer_millis() - press_start_time;
}