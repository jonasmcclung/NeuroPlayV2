#include <xc.h>
#include <stdint.h>
#include <string.h>

#include "oled.h"
#include "i2c.h"

#define FCY 16000000UL
#include <libpic30.h>

#define OLED_PAGES 16
#define OLED_BUFFER_SIZE 2048

// Local copy of OLED display memory
static uint8_t framebuffer[OLED_BUFFER_SIZE];

// Each bit represents a page requiring an update
static uint16_t dirty_pages = 0xFFFF;

void oled_command(uint8_t command)
{
    i2c_start();

    i2c_write(OLED_ADDRESS << 1);
    i2c_write(0x00);
    i2c_write(command);

    i2c_stop();
}

void oled_init(void)
{
    __delay_ms(100);

    oled_command(0xAE);

    oled_command(0xD5);
    oled_command(0x51);

    oled_command(0x20);

    oled_command(0x81);
    oled_command(0x4F);

    oled_command(0xAD);
    oled_command(0x8A);

    oled_command(0xA0);
    oled_command(0xC0);

    oled_command(0xDC);
    oled_command(0x00);

    oled_command(0xD3);
    oled_command(0x00);

    oled_command(0xD9);
    oled_command(0x22);

    oled_command(0xDB);
    oled_command(0x35);

    oled_command(0xA8);
    oled_command(0x7F);

    oled_command(0xA4);
    oled_command(0xA6);

    oled_clear();
    oled_update();

    __delay_ms(100);

    oled_command(0xAF);
}

void oled_clear(void)
{
    memset(framebuffer, 0x00, OLED_BUFFER_SIZE);

    dirty_pages = 0xFFFF;
}

void oled_fill(uint8_t pattern)
{
    memset(framebuffer, pattern, OLED_BUFFER_SIZE);

    dirty_pages = 0xFFFF;
}

void oled_draw_pixel(uint8_t x,
                     uint8_t y,
                     uint8_t color)
{
    uint8_t page;
    uint8_t mask;
    uint16_t index;
    uint8_t old_value;

    // Prevent drawing outside display
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT)
        return;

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

    // Mark page only if pixel data changed
    if (framebuffer[index] != old_value)
    {
        dirty_pages |= (1u << page);
    }
}


// ============================================
// DRAW FILLED RECTANGLE
// ============================================

void oled_fill_rect(uint8_t x,
                    uint8_t y,
                    uint8_t width,
                    uint8_t height,
                    uint8_t color)
{
    uint16_t row;
    uint16_t col;

    for (row = y;
         row < (uint16_t)y + height &&
         row < OLED_HEIGHT;
         row++)
    {
        for (col = x;
             col < (uint16_t)x + width &&
             col < OLED_WIDTH;
             col++)
        {
            oled_draw_pixel(col, row, color);
        }
    }
}


// ============================================
// UPDATE MODIFIED OLED PAGES
// ============================================

void oled_update(void)
{
    uint8_t page;
    uint16_t column;

    for (page = 0; page < OLED_PAGES; page++)
    {
        // Skip unchanged pages
        if (!(dirty_pages & (1u << page)))
            continue;

        // Set page and column address
        oled_command(0xB0 | page);
        oled_command(0x00);
        oled_command(0x10);

        i2c_start();

        i2c_write(OLED_ADDRESS << 1);
        i2c_write(0x40);

        for (column = 0; column < OLED_WIDTH; column++)
        {
            i2c_write(
                framebuffer[
                    (uint16_t)page * OLED_WIDTH + column
                ]
            );
        }

        i2c_stop();

        // Page has been transmitted
        dirty_pages &= ~(1u << page);
    }
}