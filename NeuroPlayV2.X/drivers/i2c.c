#include <xc.h>
#include "i2c.h"

static void i2c_wait_idle(void)
{
    while ((I2C1CON & 0x001F) ||
           I2C1STATbits.TRSTAT);
}

void i2c_init(void)
{
    // SCL: RB8, pin 17
    // SDA: RB9, pin 18
    TRISBbits.TRISB8 = 1;
    TRISBbits.TRISB9 = 1;

    I2C1CON = 0;
    I2C1STAT = 0;

    // Approximately 400 kHz I2C Fast Mode
    I2C1BRG = 37;

    // Enable slew rate control for Fast Mode
    I2C1CONbits.DISSLW = 0;

    // Enable I2C1 peripheral
    I2C1CONbits.I2CEN = 1;
}

void i2c_start(void)
{
    i2c_wait_idle();

    I2C1CONbits.SEN = 1;

    while (I2C1CONbits.SEN);
}

void i2c_stop(void)
{
    i2c_wait_idle();

    I2C1CONbits.PEN = 1;

    while (I2C1CONbits.PEN);
}

uint8_t i2c_write(uint8_t data)
{
    i2c_wait_idle();

    I2C1TRN = data;

    while (I2C1STATbits.TBF);
    while (I2C1STATbits.TRSTAT);

    // Return 1 if acknowledged
    return !I2C1STATbits.ACKSTAT;
}

uint8_t i2c_probe(uint8_t address)
{
    uint8_t acknowledged;

    i2c_start();

    acknowledged = i2c_write(address << 1);

    i2c_stop();

    return acknowledged;
}