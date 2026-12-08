#include <xc.h>
#include <stdint.h>
#include <string.h>

#include "oled.h"
#include "i2c.h"

#define FCY 16000000UL
#include <libpic30.h>

#define OLED_PAGES       (OLED_HEIGHT / 8)
#define OLED_BUFFER_SIZE (OLED_WIDTH * OLED_PAGES)
#define OLED_ALL_PAGES   ((1u << OLED_PAGES) - 1u)

static uint8_t framebuffer[OLED_BUFFER_SIZE];
static uint16_t dirty_pages = OLED_ALL_PAGES;
static uint8_t oled_address = OLED_ADDRESS;

void oled_command(uint8_t command)
{
    i2c_start();
    i2c_write(oled_address << 1);
    i2c_write(0x00);
    i2c_write(command);
    i2c_stop();
}

void oled_init(void)
{
    __delay_ms(100);

    if (i2c_probe(0x3C))
    {
        oled_address = 0x3C;
    }
    else if (i2c_probe(0x3D))
    {
        oled_address = 0x3D;
    }
    else
    {
        return;
    }

    // SSD1309 initialization sequence
    oled_command(0xFD);
    oled_command(0x12);

    oled_command(0xAE);

    oled_command(0xD5);
    oled_command(0x80);

    oled_command(0xA8);
    oled_command(0x3F);

    oled_command(0xD3);
    oled_command(0x00);

    oled_command(0x40);

    // Page addressing matches the framebuffer layout.
    oled_command(0x20);
    oled_command(0x02);

    // Display orientation
    oled_command(0xA1);
    oled_command(0xC8);

    oled_command(0xDA);
    oled_command(0x12);

    oled_command(0x81);
    oled_command(0x7F);

    oled_command(0xD9);
    oled_command(0x22);

    oled_command(0xDB);
    oled_command(0x34);

    oled_command(0x2E);
    oled_command(0xA4);
    oled_command(0xA6);

    oled_clear();
    oled_update();

    oled_command(0xAF);

    __delay_ms(100);
}

void oled_clear(void)
{
    memset(framebuffer, 0x00, OLED_BUFFER_SIZE);
    dirty_pages = OLED_ALL_PAGES;
}

void oled_fill(uint8_t pattern)
{
    memset(framebuffer, pattern, OLED_BUFFER_SIZE);
    dirty_pages = OLED_ALL_PAGES;
}

void oled_draw_pixel(uint8_t x, uint8_t y, uint8_t color)
{
    uint8_t page;
    uint8_t mask;
    uint16_t index;
    uint8_t old_value;

    if (x >= OLED_WIDTH || y >= OLED_HEIGHT)
        return;

    // Each framebuffer byte represents eight vertical pixels.
    page = y / 8;
    index = (uint16_t)page * OLED_WIDTH + x;
    mask = 1u << (y % 8);

    old_value = framebuffer[index];

    if (color)
    {
        framebuffer[index] |= mask;
    }
    else
    {
        framebuffer[index] &= (uint8_t)(~mask);
    }

    if (framebuffer[index] != old_value)
    {
        dirty_pages |= (1u << page);
    }
}

void oled_fill_rect(uint8_t x, uint8_t y,
                    uint8_t width, uint8_t height,
                    uint8_t color)
{
    uint16_t row;
    uint16_t col;

    for (row = y;
         row < (uint16_t)y + height && row < OLED_HEIGHT;
         row++)
    {
        for (col = x;
             col < (uint16_t)x + width && col < OLED_WIDTH;
             col++)
        {
            oled_draw_pixel(col, row, color);
        }
    }
}

void oled_update(void)
{
    uint8_t page;
    uint16_t column;

    for (page = 0; page < OLED_PAGES; page++)
    {
        // Transmit only modified pages to reduce I2C traffic.
        if (!(dirty_pages & (1u << page)))
            continue;

        oled_command(0xB0 | page);
        oled_command(0x00);
        oled_command(0x10);

        i2c_start();
        i2c_write(oled_address << 1);
        i2c_write(0x40);

        for (column = 0; column < OLED_WIDTH; column++)
        {
            i2c_write(framebuffer[
                (uint16_t)page * OLED_WIDTH + column
            ]);
        }

        i2c_stop();

        dirty_pages &= ~(1u << page);
    }
}
