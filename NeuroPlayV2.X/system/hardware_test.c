#include "hardware_test.h"
#include "graphics.h"
#include "../drivers/buttons.h"
#include "../drivers/leds.h"
#include "../drivers/neopixel.h"

static uint8_t mode, previous;

static const char *const colors[] = {
    "RED", "YELLOW", "BLUE", "GREEN", "PURPLE", "WHITE", "OFF"
};

static const uint8_t rgb[][3] = {
    {255, 0, 0}, {255, 180, 0}, {0, 0, 255},
    {0, 255, 0}, {180, 0, 255}, {255, 255, 255}, {0, 0, 0}
};

static void draw(uint8_t mask)
{
    gfx_clear();
    gfx_draw_screen_border();
    gfx_draw_text(38, 4, "HARDWARE TEST");
    if (mode == 0)
    {
        gfx_draw_text(5, 16, "RED:");
        gfx_draw_text(5, 25, "YELLOW:");
        gfx_draw_text(5, 34, "BLUE:");
        gfx_draw_text(75, 16, mask & BUTTON_RED ? "PRESSED" : "RELEASED");
        gfx_draw_text(75, 25, mask & BUTTON_YELLOW ? "PRESSED" : "RELEASED");
        gfx_draw_text(75, 34, mask & BUTTON_BLUE ? "PRESSED" : "RELEASED");
    }
    else if (mode < 5)
    {
        gfx_draw_text(5, 17, "LED OUTPUT TEST");
        gfx_draw_text(5, 30, mode == 1 ? "RED" : mode == 2 ? "YELLOW" : mode == 3 ? "BLUE" : "ALL OFF");
    }
    else
    {
        gfx_draw_text(5, 17, "NEOPIXEL TEST");
        gfx_draw_text(5, 30, colors[mode - 5]);
    }
    gfx_draw_text(5, 46, "PRESS SEL: NEXT TEST");
    gfx_draw_text(5, 55, "HOLD SEL: MENU");
    gfx_update();
}

void hardware_test_init(void)
{
    mode = 0;
    previous = buttons_read();
    leds_set(previous);
    draw(previous);
}

void hardware_test_update(uint8_t short_press)
{
    uint8_t mask = buttons_read();
    if (short_press)
    {
        mode = (mode + 1u) % 12u;
        if (mode >= 5)
        {
            leds_set(0);
            neopixel_set_rgb(rgb[mode - 5][0], rgb[mode - 5][1], rgb[mode - 5][2]);
        }
        else
        {
            neopixel_off();
        }
        draw(mask);
    }
    else if (mode == 0 && mask != previous)
    {
        draw(mask);
    }
    previous = mask;
    leds_set(mode == 0 ? mask : mode >= 4 ? 0u : (1u << (mode - 1u)));
}

void hardware_test_exit(void)
{
    neopixel_off();
    leds_set(0);
}
