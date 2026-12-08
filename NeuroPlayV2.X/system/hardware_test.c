#include "hardware_test.h"
#include "graphics.h"
#include "../drivers/buttons.h"
#include "../drivers/leds.h"
#include "../drivers/neopixel.h"
#include "../drivers/buzzer.h"

static uint8_t mode, previous;
static const uint16_t tones[] = {1000, 2000, 3000};
static const char *const tone_labels[] = {"1000 HZ", "2000 HZ", "3000 HZ"};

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
    else if (mode < 12)
    {
        gfx_draw_text(5, 17, "NEOPIXEL TEST");
        gfx_draw_text(5, 30, colors[mode - 5]);
    }
    else
    {
        gfx_draw_text(5, 17, "BUZZER TEST");
        gfx_draw_text(5, 27, tone_labels[mode - 12]);
        gfx_draw_text(5, 37, "ANY BTN: REPLAY");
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
        buzzer_stop();
        mode = (mode + 1u) % 15u;
        if (mode >= 5 && mode < 12)
        {
            leds_set(0);
            neopixel_set_rgb(rgb[mode - 5][0], rgb[mode - 5][1], rgb[mode - 5][2]);
        }
        else
        {
            neopixel_off();
        }
        draw(mask);
        if (mode >= 12)
            buzzer_play(tones[mode - 12], 500);
    }
    else if (mode == 0 && mask != previous)
    {
        draw(mask);
    }
    if (!short_press && mode >= 12 && (mask & (uint8_t)~previous))
        buzzer_play(tones[mode - 12], 500);

    previous = mask;
    leds_set(mode == 0 ? mask : mode >= 4 ? 0u : (1u << (mode - 1u)));
}

void hardware_test_exit(void)
{
    buzzer_stop();
    neopixel_off();
    leds_set(0);
}
