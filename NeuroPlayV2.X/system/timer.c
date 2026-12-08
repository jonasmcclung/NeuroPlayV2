#include <xc.h>
#include "timer.h"

#define TIMER_FCY 16000000UL
#define TIMER_FREQUENCY 1000UL
#define TIMER_PRESCALER 1UL

#define TIMER_PERIOD \
    ((TIMER_FCY / TIMER_PRESCALER / TIMER_FREQUENCY) - 1UL)

// Volatile is necessary because the interrupt modifies
// this counter asynchronously to the main program.
static volatile uint32_t system_ticks = 0;


void timer_init(void)
{
    IEC0bits.T1IE = 0;

    T1CON = 0;
    TMR1 = 0;
    system_ticks = 0;

    // Internal instruction clock with a 1:1 prescaler
    // produces a nominal 1 ms period when PR1 = 15999.
    T1CONbits.TCS = 0;
    T1CONbits.TGATE = 0;
    T1CONbits.TCKPS = 0;

    PR1 = (uint16_t)TIMER_PERIOD;

    // Clear pending interrupts before enabling Timer1.
    // Priority 4 leaves higher priorities available
    // for future time-critical peripherals.
    IPC0bits.T1IP = 4;
    IFS0bits.T1IF = 0;
    IEC0bits.T1IE = 1;

    T1CONbits.TON = 1;
}


void __attribute__((interrupt, no_auto_psv))
_T1Interrupt(void)
{
    IFS0bits.T1IF = 0;

    // Keep interrupt execution short to avoid delaying
    // other peripherals and application processing.
    system_ticks++;
}


uint32_t timer_millis(void)
{
    uint32_t ticks;
    uint8_t interrupt_enabled;

    // A 32-bit read is not inherently atomic on the
    // 16-bit PIC24. Temporarily disable the Timer1
    // interrupt to prevent a partially updated reading.
    interrupt_enabled = IEC0bits.T1IE;

    IEC0bits.T1IE = 0;

    ticks = system_ticks;

    IEC0bits.T1IE = interrupt_enabled;

    return ticks;
}


uint32_t timer_elapsed(uint32_t start_time)
{
    // Unsigned subtraction handles counter rollover
    // without requiring a special reset condition.
    return timer_millis() - start_time;
}


uint8_t timer_expired(uint32_t start_time,
                      uint32_t interval_ms)
{
    return timer_elapsed(start_time) >= interval_ms;
}