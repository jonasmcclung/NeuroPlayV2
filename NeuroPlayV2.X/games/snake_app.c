#include "snake_app.h"
#include "snake.h"

#include "../system/graphics.h"

#define UI_WIDTH 128
#define UI_CHAR_WIDTH 4

static SnakeAppState app_state;

// Preserve the session high score even when the player
// exits Snake and launches it again from the main menu.
static uint16_t high_score = 0;

static uint16_t elapsed_ms = 0;

volatile uint16_t current_score = 0;
volatile uint16_t current_length = 3;
volatile uint8_t current_level = 1;
volatile uint16_t current_interval = 200;

volatile uint8_t game_finished = 0;
volatile uint8_t game_victory = 0;

volatile SnakeAppState current_state;


static void draw_centered_text(uint16_t y,
                               const char *text)
{
    uint16_t count = 0;
    uint16_t width;
    uint16_t x;

    const char *ptr = text;

    while (*ptr)
    {
        count++;
        ptr++;
    }

    if (count == 0)
        return;

    width = count * UI_CHAR_WIDTH - 1;

    if (width >= UI_WIDTH)
        x = 0;
    else
        x = (UI_WIDTH - width) / 2;

    gfx_draw_text(x, y, text);
}


static void draw_centered_number(uint16_t y,
                                 uint16_t value)
{
    char reversed[5];
    char text[6];

    uint8_t count = 0;
    uint8_t i;

    // Convert integers without formatted-I/O overhead.
    // Five decimal digits cover the uint16_t range.
    do
    {
        reversed[count++] = '0' + value % 10;
        value /= 10;
    }
    while (value && count < sizeof(reversed));

    for (i = 0; i < count; i++)
    {
        text[i] = reversed[count - 1 - i];
    }

    text[count] = '\0';

    draw_centered_text(y, text);
}


static void draw_start_screen(void)
{
    gfx_clear();
    gfx_draw_border();

    draw_centered_text(4, "NEUROPLAY");
    draw_centered_text(30, "SNAKE");

    gfx_draw_cell(4, 5, GFX_WHITE);
    gfx_draw_cell(5, 5, GFX_WHITE);
    gfx_draw_cell(6, 5, GFX_WHITE);
    gfx_draw_cell(7, 5, GFX_WHITE);
    gfx_draw_cell(8, 5, GFX_WHITE);

    gfx_draw_cell_inset(8, 5, 2, GFX_BLACK);
    gfx_draw_cell_inset(11, 5, 2, GFX_WHITE);

    draw_centered_text(69, "HIGH SCORE");
    draw_centered_number(79, high_score);

    draw_centered_text(96, "PRESS SEL TO PLAY");
    draw_centered_text(111, "HOLD SEL FOR MENU");

    gfx_update();
}


static void draw_pause_screen(void)
{
    gfx_clear();
    gfx_draw_border();

    draw_centered_text(4, "NEUROPLAY");
    draw_centered_text(34, "PAUSED");

    draw_centered_text(54, "SCORE");
    draw_centered_number(64, snake_get_score());

    draw_centered_text(92, "PRESS SEL TO RESUME");
    draw_centered_text(107, "HOLD SEL FOR MENU");

    gfx_update();
}


static void draw_end_screen(void)
{
    gfx_clear();
    gfx_draw_border();

    draw_centered_text(4, "NEUROPLAY");

    if (snake_is_won())
    {
        draw_centered_text(28, "YOU WIN");
    }
    else
    {
        draw_centered_text(28, "GAME OVER");
    }

    draw_centered_text(46, "FINAL SCORE");
    draw_centered_number(56, snake_get_score());

    draw_centered_text(73, "HIGH SCORE");
    draw_centered_number(83, high_score);

    draw_centered_text(99, "PRESS SEL TO RETRY");
    draw_centered_text(111, "HOLD SEL FOR MENU");

    gfx_update();
}


static void start_game(void)
{
    elapsed_ms = 0;

    snake_init();

    app_state = SNAKE_STATE_PLAYING;
}


static void resume_game(void)
{
    // Allow a full movement interval after resuming.
    elapsed_ms = 0;

    // The pause screen replaced the framebuffer, so
    // reconstruct the scene without resetting game data.
    gfx_clear();
    gfx_draw_border();

    // Restore the HUD explicitly because snake_draw()
    // may skip rendering unchanged cached statistics.
    gfx_draw_hud(
        snake_get_score(),
        snake_get_level()
    );

    snake_draw();

    app_state = SNAKE_STATE_PLAYING;
}


static void update_debug_variables(void)
{
    current_score = snake_get_score();
    current_length = snake_get_length();
    current_level = snake_get_level();
    current_interval = snake_get_interval();

    game_finished = snake_is_game_over();
    game_victory = snake_is_won();

    current_state = app_state;
}


void snake_app_init(void)
{
    elapsed_ms = 0;

    app_state = SNAKE_STATE_START;
    current_state = app_state;

    // Reset diagnostic values for the new application
    // session without clearing the stored high score.
    current_score = 0;
    current_length = 3;
    current_level = 1;
    current_interval = 200;

    game_finished = 0;
    game_victory = 0;

    draw_start_screen();
}


void snake_app_update(uint16_t delta_ms,
                      uint8_t button_pressed)
{
    uint16_t score;

    // Button events are supplied by the console.
    // Do not poll or consume joystick button events here.

    switch (app_state)
    {
        case SNAKE_STATE_START:

            if (button_pressed)
            {
                start_game();
            }

            break;

        case SNAKE_STATE_PLAYING:

            if (button_pressed)
            {
                app_state = SNAKE_STATE_PAUSED;

                draw_pause_screen();

                break;
            }

            snake_process_input();

            elapsed_ms += delta_ms;

            if (elapsed_ms >= snake_get_interval())
            {
                elapsed_ms = 0;

                snake_update();

                score = snake_get_score();

                if (score > high_score)
                {
                    high_score = score;
                }

                if (snake_is_game_over())
                {
                    if (snake_is_won())
                    {
                        app_state = SNAKE_STATE_VICTORY;
                    }
                    else
                    {
                        app_state = SNAKE_STATE_GAME_OVER;
                    }

                    draw_end_screen();
                }
                else
                {
                    snake_draw();
                }
            }

            break;

        case SNAKE_STATE_PAUSED:

            if (button_pressed)
            {
                resume_game();
            }

            break;

        case SNAKE_STATE_GAME_OVER:
        case SNAKE_STATE_VICTORY:

            if (button_pressed)
            {
                start_game();
            }

            break;
    }

    if (app_state != SNAKE_STATE_START)
    {
        update_debug_variables();
    }
}


SnakeAppState snake_app_get_state(void)
{
    return app_state;
}


uint16_t snake_app_get_high_score(void)
{
    return high_score;
}