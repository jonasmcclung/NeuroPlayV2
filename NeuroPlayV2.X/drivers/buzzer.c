#include <xc.h>
#include "buzzer.h"

#define BUZZER_FCY 16000000UL

static volatile uint32_t edges_remaining;

void buzzer_stop(void)
{
    IEC0bits.T2IE = 0;
    T2CONbits.TON = 0;
    IFS0bits.T2IF = 0;
    LATAbits.LATA4 = 0;
    edges_remaining = 0;
}

void buzzer_init(void)
{
    buzzer_stop();
    T2CON = 0;
    TMR2 = 0;
    TRISAbits.TRISA4 = 0;
    // Keep audio below the system clock interrupt priority.
    IPC1bits.T2IP = 2;
}

void buzzer_play(uint16_t frequency_hz, uint16_t duration_ms)
{
    uint32_t edge_rate;

    buzzer_stop();
    if (frequency_hz < 125 || frequency_hz > 4000 || !duration_ms)
        return;

    // Two timer interrupts produce one complete waveform cycle.
    edge_rate = 2UL * frequency_hz;
    PR2 = (uint16_t)(BUZZER_FCY / edge_rate - 1UL);
    edges_remaining = (edge_rate * duration_ms + 999UL) / 1000UL;
    TMR2 = 0;
    IFS0bits.T2IF = 0;
    IEC0bits.T2IE = 1;
    T2CONbits.TON = 1;
}

void __attribute__((interrupt, no_auto_psv)) _T2Interrupt(void)
{
    IFS0bits.T2IF = 0;
    if (edges_remaining && --edges_remaining)
    {
        LATAbits.LATA4 ^= 1;
    }
    else
    {
        buzzer_stop();
    }
}
