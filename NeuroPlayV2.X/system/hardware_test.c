#include "hardware_test.h"
#include "graphics.h"
#include "../drivers/buttons.h"
#include "../drivers/leds.h"

static uint8_t mode, previous;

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
    else
    {
        gfx_draw_text(5, 17, "LED OUTPUT TEST");
        gfx_draw_text(5, 30, mode == 1 ? "RED" : mode == 2 ? "YELLOW" : mode == 3 ? "BLUE" : "ALL OFF");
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
        mode = (mode + 1u) % 5u;
        draw(mask);
    }
    else if (mode == 0 && mask != previous)
    {
        draw(mask);
    }
    previous = mask;
    leds_set(mode == 0 ? mask : mode == 4 ? 0u : (1u << (mode - 1u)));
}

void hardware_test_exit(void)
{
    leds_set(0);
}
