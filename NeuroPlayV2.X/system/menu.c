#include "menu.h"
#include "graphics.h"
#include "../drivers/joystick.h"

#define UI_WIDTH 128
#define UI_CHAR_WIDTH 4

static const char * const game_names[MENU_GAME_COUNT] =
{
    "SNAKE",
    "STOP THE WATCH",
    "MEMORY GAME"
};

static MenuGame selected_game = MENU_SNAKE;

// Require neutral joystick position between selections.
static uint8_t navigation_ready = 0;

static void draw_centered_text(uint16_t y,
                               const char *text)
{
    const char *ptr = text;

    uint16_t count = 0;
    uint16_t width;
    uint16_t x;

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

void menu_init(void)
{

    navigation_ready = 0;

    menu_draw();
}

void menu_update(void)
{
    JoystickDirection direction;

    direction = joystick_get_direction();

    if (direction == JOY_CENTER)
    {
        navigation_ready = 1;
        return;
    }

    if (!navigation_ready)
        return;

    if (direction == JOY_UP)
    {

        if (selected_game == MENU_SNAKE)
        {
            selected_game =
                (MenuGame)(MENU_GAME_COUNT - 1);
        }
        else
        {
            selected_game =
                (MenuGame)(selected_game - 1);
        }
    }
    else if (direction == JOY_DOWN)
    {
        selected_game =
            (MenuGame)(selected_game + 1);

        if (selected_game >= MENU_GAME_COUNT)
        {
            selected_game = MENU_SNAKE;
        }
    }
    else
    {
        return;
    }

    navigation_ready = 0;

    menu_draw();
}

void menu_draw(void)
{
    uint8_t i;
    uint16_t y;

    gfx_clear();
    gfx_draw_screen_border();

    draw_centered_text(4, "NEUROPLAY");
    draw_centered_text(13, "SELECT GAME");

    for (i = 0; i < MENU_GAME_COUNT; i++)
    {
        y = 23 + i * 9;

        draw_centered_text(y, game_names[i]);

        if (i == selected_game)
        {
            gfx_draw_text(12, y, ":");
            gfx_draw_text(112, y, ":");
        }
    }

    draw_centered_text(51, "UP DOWN TO SELECT");
    draw_centered_text(58, "PRESS SEL TO OPEN");

    gfx_update();
}

MenuGame menu_get_selected(void)
{
    return selected_game;
}

void menu_draw_unavailable(MenuGame game)
{
    if (game >= MENU_GAME_COUNT)
        return;

    gfx_clear();
    gfx_draw_screen_border();

    draw_centered_text(4, "NEUROPLAY");

    draw_centered_text(20, game_names[game]);
    draw_centered_text(31, "COMING SOON");

    draw_centered_text(45, "PRESS SEL");
    draw_centered_text(54, "TO RETURN");

    gfx_update();
}
