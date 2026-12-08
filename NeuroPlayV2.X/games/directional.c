#include "directional.h"
#include "../drivers/joystick.h"
#include "../drivers/leds.h"
#include "../drivers/neopixel.h"
#include "../drivers/buzzer.h"
#include "../drivers/oled.h"
#include "../system/graphics.h"
#include "../system/timer.h"

#define ROUNDS 10u
#define MAX_WINDOW 2000u
#define MIN_WINDOW 500u

typedef enum { READY, CENTER, WAIT, ACTIVE, FEEDBACK, RESULTS } State;
static State state;
static JoystickDirection target;
static uint8_t round, correct, wins, losses;
static uint16_t score, high_score, best_ms, last_ms, window_ms, wait_ms;
static uint32_t since, total_ms, rng = 0x9E3779B9UL;
static const char *message;

static uint32_t random_next(void)
{
    rng ^= rng << 13;
    rng ^= rng >> 17;
    rng ^= rng << 5;
    return rng;
}

static void number(uint16_t x, uint16_t y, uint16_t value)
{
    char text[6];
    uint8_t i = 5;
    text[i] = '\0';
    do { text[--i] = '0' + value % 10u; value /= 10u; } while (value);
    gfx_draw_text(x, y, &text[i]);
}

static void center(uint16_t y, const char *text)
{
    uint16_t n = 0;
    while (text[n]) n++;
    gfx_draw_text(n && n < 32u ? (128u - (n * 4u - 1u)) / 2u : 0u, y, text);
}

static void arrow(void)
{
    int16_t x, y, u, v, a, b;
    // Rotate a filled upward arrow into the requested direction.
    for (y = -12; y <= 12; y++)
        for (x = -12; x <= 12; x++)
        {
            if (!((y <= 0 && x >= -(y + 12) && x <= y + 12) ||
                  (y > 0 && x >= -4 && x <= 4))) continue;
            u = x; v = y;
            if (target == JOY_DOWN) { u = -x; v = -y; }
            else if (target == JOY_LEFT) { u = y; v = -x; }
            else if (target == JOY_RIGHT) { u = -y; v = x; }
            a = 64 + u; b = 36 + v;
            oled_draw_pixel((uint8_t)a, (uint8_t)b, OLED_WHITE);
        }
}

static void draw(void)
{
    gfx_clear();
    gfx_draw_screen_border();
    center(4, "DIRECTIONAL REACTION");
    if (state == READY)
    {
        center(15, "FOLLOW THE ARROW");
        center(24, "MOVE JOYSTICK");
        gfx_draw_text(5, 35, "HIGH SCORE:"); number(53, 35, high_score);
        center(46, "PRESS SEL TO PLAY");
    }
    else if (state == RESULTS)
    {
        gfx_draw_text(5, 13, "SCORE:"); number(30, 13, score);
        gfx_draw_text(68, 13, "BEST:"); number(90, 13, high_score);
        gfx_draw_text(5, 22, "AVG MS:"); gfx_draw_text(68, 22, "FAST:");
        if (correct) { number(36, 22, (uint16_t)(total_ms / correct)); number(90, 22, best_ms); }
        else { gfx_draw_text(36, 22, "N/A"); gfx_draw_text(90, 22, "N/A"); }
        gfx_draw_text(5, 32, "ACCURACY:"); number(45, 32, (uint16_t)correct * 10u);
        gfx_draw_text(59, 32, "%");
        center(46, "SEL TO RETRY");
    }
    else
    {
        gfx_draw_text(5, 14, "ROUND:"); number(30, 14, round);
        gfx_draw_text(65, 14, "SCORE:"); number(90, 14, score);
        if (state == CENTER) center(30, "CENTER JOYSTICK");
        else if (state == WAIT) center(30, "WAIT FOR ARROW");
        else if (state == ACTIVE) arrow();
        else if (state == FEEDBACK)
        {
            center(28, message);
            if (last_ms != 0xFFFFu) { gfx_draw_text(42, 40, "MS:"); number(58, 40, last_ms); }
        }
    }
    center(56, "HOLD SEL FOR MENU");
    gfx_update();
}

void directional_exit(void)
{
    leds_set(0);
    neopixel_off();
    buzzer_stop();
}

void directional_init(void)
{
    directional_exit();
    state = READY;
    draw();
}

static void next_round(void)
{
    directional_exit();
    if (round == ROUNDS)
    {
        if (score > high_score) high_score = score;
        state = RESULTS;
    }
    else { round++; state = CENTER; }
    draw();
    since = timer_millis();
}

static void start(void)
{
    rng ^= timer_millis();
    if (!rng) rng = 1;
    round = correct = wins = losses = 0;
    score = 0;
    total_ms = 0;
    best_ms = 0xFFFFu;
    window_ms = MAX_WINDOW;
    next_round();
}

static void finish(uint8_t outcome, uint16_t elapsed)
{
    last_ms = 0xFFFFu;
    if (outcome == 0u)
    {
        correct++;
        last_ms = elapsed;
        total_ms += elapsed;
        if (elapsed < best_ms) best_ms = elapsed;
        score += 100u + (uint16_t)(100UL * (window_ms - elapsed) / window_ms);
        message = "CORRECT!";
        losses = 0;
        if (++wins == 3u) { if (window_ms > MIN_WINDOW) window_ms -= 250u; wins = 0; }
        neopixel_set_rgb(0, 255, 0);
        buzzer_play(4000, 120);
    }
    else
    {
        score = score > 50u ? score - 50u : 0;
        message = outcome == 1u ? "FALSE START" : outcome == 2u ? "TOO SLOW" : "WRONG DIRECTION";
        wins = 0;
        if (++losses == 2u) { if (window_ms < MAX_WINDOW) window_ms += 250u; losses = 0; }
        neopixel_set_rgb(180, 0, 255);
        buzzer_play(1500, 250);
    }
    state = FEEDBACK;
    draw();
    since = timer_millis();
}

void directional_update(uint8_t short_press)
{
    JoystickDirection direction = joystick_get_direction();
    uint32_t elapsed = timer_elapsed(since);
    switch (state)
    {
        case READY:
        case RESULTS:
            if (short_press) start();
            break;
        case CENTER:
            if (direction != JOY_CENTER) since = timer_millis();
            else if (elapsed >= 100u)
            {
                wait_ms = 700u + (uint16_t)(random_next() % 1801u);
                state = WAIT;
                draw();
                since = timer_millis();
            }
            break;
        case WAIT:
            if (direction != JOY_CENTER) finish(1, 0);
            else if (elapsed >= wait_ms)
            {
                static const JoystickDirection directions[] = { JOY_UP, JOY_DOWN, JOY_LEFT, JOY_RIGHT };
                target = directions[random_next() % 4u];
                state = ACTIVE;
                draw();
                // Reject movement during the OLED transfer as ambiguous.
                since = timer_millis();
                if (joystick_get_direction() != JOY_CENTER) finish(1, 0);
            }
            break;
        case ACTIVE:
            if (elapsed >= window_ms) finish(2, 0);
            else if (direction != JOY_CENTER) finish(direction == target ? 0 : 3, (uint16_t)elapsed);
            break;
        case FEEDBACK:
            if (elapsed >= 800u) next_round();
            break;
    }
}
