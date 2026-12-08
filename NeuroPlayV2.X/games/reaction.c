#include "reaction.h"
#include "../system/graphics.h"
#include "../system/timer.h"
#include "../drivers/buttons.h"
#include "../drivers/leds.h"
#include "../drivers/neopixel.h"
#include "../drivers/buzzer.h"

#define ROUND_COUNT 10u
#define START_WINDOW 2000u
#define MIN_WINDOW 500u
#define MAX_WINDOW 2000u
#define PENALTY 50u

typedef enum { READY, RELEASE, WAIT, ACTIVE, FEEDBACK, RESULTS } ReactionState;
static ReactionState state;
static uint8_t round, correct, target, previous, wins, misses;
static uint16_t score, high_score, window, wait_ms, best_ms, last_ms;
static uint32_t since, total_ms, rng = 1;
static const char *message;
static const uint8_t masks[] = {BUTTON_RED, BUTTON_YELLOW, BUTTON_BLUE};
static const uint8_t lamps[] = {LED_RED, LED_YELLOW, LED_BLUE};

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

static void draw(void)
{
    gfx_clear();
    gfx_draw_screen_border();
    gfx_draw_text(38, 4, "REACTION TIME");
    if (state == READY)
    {
        gfx_draw_text(5, 14, "PRESS MATCHING LED BUTTON");
        gfx_draw_text(5, 24, "10 ROUNDS - ADAPTIVE");
        gfx_draw_text(5, 34, "HIGH SCORE:"); number(53, 34, high_score);
        gfx_draw_text(5, 46, "PRESS SEL TO PLAY");
    }
    else if (state == RESULTS)
    {
        gfx_draw_text(5, 12, "SCORE:"); number(45, 12, score);
        gfx_draw_text(72, 12, "BEST:"); number(92, 12, high_score);
        gfx_draw_text(5, 21, "AVG MS:");
        gfx_draw_text(5, 30, "FASTEST MS:");
        if (correct)
        {
            number(53, 21, (uint16_t)(total_ms / correct));
            number(53, 30, best_ms);
        }
        else
        {
            gfx_draw_text(53, 21, "N/A"); gfx_draw_text(53, 30, "N/A");
        }
        gfx_draw_text(5, 39, "ACCURACY:"); number(53, 39, correct * 10u);
        gfx_draw_text(70, 39, "%");
        gfx_draw_text(5, 48, "SEL TO RETRY");
    }
    else
    {
        gfx_draw_text(5, 14, "ROUND:"); number(29, 14, round);
        gfx_draw_text(65, 14, "SCORE:"); number(89, 14, score);
        if (state == RELEASE) gfx_draw_text(5, 29, "RELEASE BUTTONS");
        if (state == WAIT) gfx_draw_text(5, 29, "WAIT FOR LED");
        if (state == ACTIVE) gfx_draw_text(5, 29, "REACT!");
        if (state == FEEDBACK)
        {
            gfx_draw_text(5, 29, message);
            if (last_ms != 0xFFFFu)
            {
                gfx_draw_text(5, 39, "TIME MS:"); number(41, 39, last_ms);
            }
        }
        gfx_draw_text(5, 47, "WINDOW MS:"); number(49, 47, window);
    }
    gfx_draw_text(5, 56, "HOLD SEL FOR MENU");
    gfx_update();
}

void reaction_exit(void)
{
    leds_set(0);
    neopixel_off();
    buzzer_stop();
}

void reaction_init(void)
{
    reaction_exit();
    state = READY;
    previous = buttons_read();
    draw();
}

static void next_round(void)
{
    reaction_exit();
    if (round == ROUND_COUNT)
    {
        if (score > high_score) high_score = score;
        state = RESULTS;
    }
    else
    {
        round++;
        state = RELEASE;
    }
    draw();
}

static void start(void)
{
    rng ^= timer_millis();
    if (!rng) rng = 1;
    round = correct = wins = misses = 0;
    score = 0;
    total_ms = 0;
    best_ms = 0xFFFFu;
    window = START_WINDOW;
    next_round();
}

static void finish_round(const char *reason, uint8_t success, uint16_t elapsed)
{
    leds_set(0);
    message = reason;
    last_ms = success ? elapsed : 0xFFFFu;
    if (success)
    {
        correct++;
        total_ms += elapsed;
        if (elapsed < best_ms) best_ms = elapsed;
        score += 100u + (uint16_t)(100UL * (window - elapsed) / window);
        misses = 0;
        if (++wins == 3u)
        {
            window = window > MIN_WINDOW + 250u ? window - 250u : MIN_WINDOW;
            wins = 0;
        }
        neopixel_set_rgb(0, 255, 0);
        buzzer_play(4000, 120);
    }
    else
    {
        score = score > PENALTY ? score - PENALTY : 0;
        wins = 0;
        if (++misses == 2u)
        {
            window = window < MAX_WINDOW - 250u ? window + 250u : MAX_WINDOW;
            misses = 0;
        }
        neopixel_set_rgb(180, 0, 255);
        buzzer_play(1500, 250);
    }
    state = FEEDBACK;
    draw();
    since = timer_millis();
}

void reaction_update(uint8_t short_press)
{
    uint8_t mask = buttons_read();
    uint8_t edge = mask & (uint8_t)~previous;
    uint32_t elapsed = timer_elapsed(since);
    previous = mask;

    switch (state)
    {
        case READY:
        case RESULTS:
            if (short_press) start();
            break;
        case RELEASE:
            if (!mask && !buttons_raw())
            {
                wait_ms = 700u + (uint16_t)(random_next() % 1801u);
                target = (uint8_t)(random_next() % 3u);
                state = WAIT;
                draw();
                since = timer_millis();
            }
            break;
        case WAIT:
            if (mask) finish_round("FALSE START", 0, 0);
            else if (elapsed >= wait_ms && !buttons_raw())
            {
                state = ACTIVE;
                draw();
                // Complete the OLED transfer before starting reaction timing.
                if (buttons_raw()) finish_round("FALSE START", 0, 0);
                else
                {
                    leds_set(lamps[target]);
                    since = timer_millis();
                }
            }
            break;
        case ACTIVE:
            if (elapsed >= window) finish_round("TOO SLOW", 0, 0);
            else if (edge)
            {
                if (mask == masks[target]) finish_round("CORRECT!", 1, (uint16_t)elapsed);
                else finish_round("WRONG BUTTON", 0, 0);
            }
            break;
        case FEEDBACK:
            if (elapsed >= 800u) next_round();
            break;
    }
}
