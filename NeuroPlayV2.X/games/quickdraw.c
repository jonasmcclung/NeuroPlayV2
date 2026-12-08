#include "quickdraw.h"
#include "../system/graphics.h"
#include "../system/timer.h"
#include "../drivers/buttons.h"
#include "../drivers/oled.h"
#include "../drivers/leds.h"
#include "../drivers/neopixel.h"
#include "../drivers/buzzer.h"

#define ROUND_COUNT 5u
#define RESPONSE_MS 2000u
#define PENALTY 100u

typedef enum { READY, RELEASE, COUNTDOWN, WAIT, ACTIVE, FEEDBACK, RESULTS } DrawState;
static DrawState state;
static uint8_t round, correct, false_starts, timeouts, count;
static uint16_t score, high_score, best_ms, last_ms, wait_ms;
static uint32_t since, total_ms, rng = 0x42B73519UL;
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

static void draw(void)
{
    gfx_clear();
    gfx_draw_screen_border();
    center(4, "QUICK DRAW");
    if (state == READY)
    {
        center(15, "WAIT FOR DRAW!");
        center(24, "PRESS ANY COLOR BUTTON");
        gfx_draw_text(5, 35, "HIGH SCORE:"); number(53, 35, high_score);
        center(46, "PRESS SEL TO PLAY");
    }
    else if (state == RESULTS)
    {
        gfx_draw_text(5, 13, "SCORE:"); number(30, 13, score);
        gfx_draw_text(68, 13, "BEST:"); number(90, 13, high_score);
        gfx_draw_text(5, 22, "AVG MS:");
        gfx_draw_text(68, 22, "FAST:");
        if (correct)
        {
            number(36, 22, (uint16_t)(total_ms / correct));
            number(90, 22, best_ms);
        }
        else
        {
            gfx_draw_text(36, 22, "N/A"); gfx_draw_text(90, 22, "N/A");
        }
        gfx_draw_text(5, 31, "FALSE STARTS:"); number(61, 31, false_starts);
        gfx_draw_text(5, 40, "TIMEOUTS:"); number(45, 40, timeouts);
        center(49, "SEL TO RETRY");
    }
    else
    {
        gfx_draw_text(5, 14, "ROUND:"); number(30, 14, round);
        gfx_draw_text(65, 14, "SCORE:"); number(90, 14, score);
        if (state == RELEASE) center(30, "RELEASE BUTTONS");
        if (state == COUNTDOWN)
        {
            center(25, "GET READY"); number(62, 38, count);
        }
        if (state == WAIT) center(32, "WAIT...");
        if (state == ACTIVE)
        {
            oled_fill_rect(8, 24, 112, 22, OLED_WHITE);
            oled_fill_rect(10, 26, 108, 18, OLED_BLACK);
            center(32, "DRAW!");
        }
        if (state == FEEDBACK)
        {
            center(28, message);
            if (last_ms != 0xFFFFu)
            {
                gfx_draw_text(42, 40, "MS:"); number(58, 40, last_ms);
            }
        }
    }
    center(56, "HOLD SEL FOR MENU");
    gfx_update();
}

void quickdraw_exit(void)
{
    leds_set(0);
    neopixel_off();
    buzzer_stop();
}

void quickdraw_init(void)
{
    quickdraw_exit();
    state = READY;
    draw();
}

static void next_round(void)
{
    quickdraw_exit();
    if (round == ROUND_COUNT)
    {
        if (score > high_score) high_score = score;
        state = RESULTS;
    }
    else
    {
        round++;
        state = RELEASE;
        since = timer_millis();
    }
    draw();
}

static void start(void)
{
    rng ^= timer_millis();
    if (!rng) rng = 1;
    round = correct = false_starts = timeouts = 0;
    score = 0;
    total_ms = 0;
    best_ms = 0xFFFFu;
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
        score += 100u + (uint16_t)(400UL * (RESPONSE_MS - elapsed) / RESPONSE_MS);
        message = "GOOD DRAW!";
        neopixel_set_rgb(0, 255, 0);
        buzzer_play(4000, 120);
    }
    else
    {
        score = score > PENALTY ? score - PENALTY : 0;
        if (outcome == 1u) { false_starts++; message = "FALSE START"; }
        else { timeouts++; message = "TOO SLOW"; }
        neopixel_set_rgb(180, 0, 255);
        buzzer_play(1500, 250);
    }
    state = FEEDBACK;
    draw();
    since = timer_millis();
}

void quickdraw_update(uint8_t short_press)
{
    uint8_t raw = buttons_raw();
    uint8_t stable = buttons_read();
    uint32_t elapsed = timer_elapsed(since);

    switch (state)
    {
        case READY:
        case RESULTS:
            if (short_press) start();
            break;
        case RELEASE:
            if (raw || stable) since = timer_millis();
            else if (elapsed >= 30u)
            {
                count = 3;
                state = COUNTDOWN;
                draw();
                since = timer_millis();
            }
            break;
        case COUNTDOWN:
            if (raw || stable) finish(1, 0);
            else if (elapsed >= 1000u)
            {
                if (--count == 0u)
                {
                    wait_ms = 1000u + (uint16_t)(random_next() % 3001u);
                    state = WAIT;
                }
                draw();
                since = timer_millis();
            }
            break;
        case WAIT:
            if (raw || stable) finish(1, 0);
            else if (elapsed >= wait_ms)
            {
                state = ACTIVE;
                draw();
                // Timing begins after the visual cue transfer; input during transfer is ambiguous.
                since = timer_millis();
                if (buttons_raw()) finish(1, 0);
            }
            break;
        case ACTIVE:
            if (elapsed >= RESPONSE_MS) finish(2, 0);
            else if (raw) finish(0, (uint16_t)elapsed);
            break;
        case FEEDBACK:
            if (elapsed >= 1000u) next_round();
            break;
    }
}
