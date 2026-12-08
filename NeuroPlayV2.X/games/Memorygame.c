#include "Memorygameheader.h"
#include "../system/graphics.h"
#include "../system/timer.h"
#include "../drivers/buttons.h"
#include "../drivers/leds.h"
#include "../drivers/neopixel.h"
#include "../drivers/buzzer.h"

#define MAX_SEQUENCE 32u

typedef enum { READY, WATCH_GAP, WATCH_COLOR, WAIT_RELEASE,
               INPUT, INPUT_FLASH, SUCCESS, FAILURE, RESULTS } MemoryState;

static MemoryState state;
static uint8_t sequence[MAX_SEQUENCE], length, position, completed;
static uint8_t high_score, previous;
static uint32_t since, rng = 1;
static const uint8_t masks[] = {BUTTON_RED, BUTTON_YELLOW, BUTTON_BLUE};
static const uint8_t lamps[] = {LED_RED, LED_YELLOW, LED_BLUE};
static const uint8_t rgb[][3] = {{255,0,0},{255,180,0},{0,0,255}};
static const uint16_t pitches[] = {2000,3000,4000};

static void number(uint16_t x, uint16_t y, uint16_t value)
{
    char text[6];
    uint8_t i = 5;
    text[i] = '\0';
    do { text[--i] = '0' + value % 10; value /= 10; } while (value);
    gfx_draw_text(x, y, &text[i]);
}

static void draw(void)
{
    gfx_clear();
    gfx_draw_screen_border();
    gfx_draw_text(42, 4, "MEMORY GAME");
    if (state == READY)
    {
        gfx_draw_text(5, 15, "WATCH AND REPEAT");
        gfx_draw_text(5, 25, "HIGH SCORE:");
        number(53, 25, high_score * 100u);
        gfx_draw_text(5, 44, "PRESS SEL TO PLAY");
    }
    else if (state == RESULTS)
    {
        gfx_draw_text(5, 13, completed == MAX_SEQUENCE ? "YOU WIN" : "GAME OVER");
        gfx_draw_text(5, 22, "SCORE:"); number(45, 22, completed * 100u);
        gfx_draw_text(5, 31, "LEVELS:"); number(45, 31, completed);
        gfx_draw_text(5, 40, "BEST:"); number(45, 40, high_score * 100u);
        gfx_draw_text(5, 48, "SEL TO RETRY");
    }
    else
    {
        gfx_draw_text(5, 14, "LEVEL:"); number(33, 14, length);
        gfx_draw_text(65, 14, "SCORE:"); number(93, 14, completed * 100u);
        if (state == WATCH_GAP || state == WATCH_COLOR)
            gfx_draw_text(5, 29, "WATCH SEQUENCE");
        else if (state == SUCCESS)
            gfx_draw_text(5, 29, "CORRECT!");
        else if (state == FAILURE)
            gfx_draw_text(5, 29, "WRONG COLOR");
        else
        {
            gfx_draw_text(5, 29, "YOUR TURN");
            number(5, 40, position);
            gfx_draw_text(17, 40, "OF"); number(29, 40, length);
        }
    }
    gfx_draw_text(5, 56, "HOLD SEL FOR MENU");
    gfx_update();
}

static void enter(MemoryState next)
{
    state = next;
    draw();
    since = timer_millis();
}

static void append_color(void)
{
    // Xorshift32 seeded by player start timing.
    rng ^= rng << 13;
    rng ^= rng >> 17;
    rng ^= rng << 5;
    sequence[length++] = (uint8_t)(rng % 3u);
}

static void start(void)
{
    memory_game_exit();
    rng ^= timer_millis();
    if (!rng) rng = 1;
    length = position = completed = 0;
    append_color();
    enter(WATCH_GAP);
}

void memory_game_init(void)
{
    memory_game_exit();
    length = position = completed = 0;
    previous = buttons_read();
    enter(READY);
}

void memory_game_exit(void)
{
    buzzer_stop();
    leds_set(0);
    neopixel_off();
}

void memory_game_update(uint8_t short_press)
{
    uint8_t mask = buttons_read();
    uint8_t edge = mask & (uint8_t)~previous;
    uint8_t color;
    uint32_t elapsed = timer_elapsed(since);
    previous = mask;

    switch (state)
    {
        case READY:
        case RESULTS:
            if (short_press) start();
            break;
        case WATCH_GAP:
            if (elapsed >= 350u)
            {
                color = sequence[position];
                neopixel_set_rgb(rgb[color][0], rgb[color][1], rgb[color][2]);
                buzzer_play(pitches[color], 100);
                state = WATCH_COLOR;
                since = timer_millis();
            }
            break;
        case WATCH_COLOR:
            if (elapsed >= 600u)
            {
                neopixel_off();
                if (++position == length)
                {
                    position = 0;
                    enter(WAIT_RELEASE);
                }
                else
                {
                    state = WATCH_GAP;
                    since = timer_millis();
                }
            }
            break;
        case WAIT_RELEASE:
            // Require a fresh press after playback or a previous answer.
            if (!mask) state = INPUT;
            break;
        case INPUT:
            if (!edge) break;
            color = sequence[position];
            if (mask != masks[color])
            {
                neopixel_set_rgb(180, 0, 255);
                buzzer_play(1500, 300);
                enter(FAILURE);
            }
            else
            {
                leds_set(lamps[color]);
                buzzer_play(pitches[color], 80);
                position++;
                enter(INPUT_FLASH);
            }
            break;
        case INPUT_FLASH:
            if (elapsed >= 150u)
            {
                leds_set(0);
                if (position == length)
                {
                    completed = length;
                    if (completed > high_score) high_score = completed;
                    neopixel_set_rgb(0, 255, 0);
                    buzzer_play(4000, 120);
                    enter(SUCCESS);
                }
                else enter(WAIT_RELEASE);
            }
            break;
        case SUCCESS:
            if (elapsed >= 850u)
            {
                neopixel_off();
                if (length == MAX_SEQUENCE) enter(RESULTS);
                else
                {
                    append_color();
                    position = 0;
                    enter(WATCH_GAP);
                }
            }
            break;
        case FAILURE:
            if (elapsed >= 850u)
            {
                neopixel_off();
                enter(RESULTS);
            }
            break;
    }
}
