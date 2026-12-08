#include "neuroplay.h"
#include "menu.h"
#include "hardware_test.h"
#include "../drivers/buttons.h"
#include "../drivers/leds.h"
#include "../drivers/neopixel.h"
#include "../drivers/buzzer.h"

#include "../drivers/joystick.h"
#include "../games/snake_app.h"
#include "../games/Memorygameheader.h"
#include "../games/reaction.h"
#include "../games/quickdraw.h"
#include "../games/directional.h"

static NeuroPlayState console_state;

// Exposed for state transition validation in MPLAB.
volatile NeuroPlayState neuroplay_current_state;

volatile uint32_t short_press_count = 0;
volatile uint32_t long_press_count = 0;


static void return_to_menu(void)
{
    console_state = NEUROPLAY_STATE_MENU;

    menu_init();
}


static void launch_selected_game(void)
{
    MenuGame selected;

    selected = menu_get_selected();

    switch (selected)
    {
        case MENU_SNAKE:

            console_state = NEUROPLAY_STATE_SNAKE;

            snake_app_init();

            break;

        case MENU_HARDWARE_TEST:
            console_state = NEUROPLAY_STATE_HARDWARE_TEST;
            hardware_test_init();
            break;

        case MENU_MEMORY_GAME:
            console_state = NEUROPLAY_STATE_MEMORY;
            memory_game_init();
            break;

        case MENU_REACTION:
            console_state = NEUROPLAY_STATE_REACTION;
            reaction_init();
            break;

        case MENU_QUICKDRAW:
            console_state = NEUROPLAY_STATE_QUICKDRAW;
            quickdraw_init();
            break;

        case MENU_DIRECTIONAL:
            console_state = NEUROPLAY_STATE_DIRECTIONAL;
            directional_init();
            break;

        case MENU_STOP_THE_WATCH:

            console_state = NEUROPLAY_STATE_UNAVAILABLE;

            menu_draw_unavailable(selected);

            break;

        default:
            return_to_menu();
            break;
    }
}


void neuroplay_init(void)
{
    buttons_init();
    leds_init();
    neopixel_init();
    buzzer_init();
    short_press_count = 0;
    long_press_count = 0;

    return_to_menu();

    neuroplay_current_state = console_state;
}


void neuroplay_update(uint16_t delta_ms)
{
    uint8_t short_press;
    uint8_t long_press;

    joystick_poll_button();
    buttons_poll();

    short_press = joystick_button_pressed();
    long_press = joystick_button_long_pressed();

    if (short_press)
        short_press_count++;

    if (long_press)
        long_press_count++;

    if (long_press)
    {
        if (console_state != NEUROPLAY_STATE_MENU)
        {
            if (console_state == NEUROPLAY_STATE_HARDWARE_TEST)
                hardware_test_exit();
            if (console_state == NEUROPLAY_STATE_MEMORY)
                memory_game_exit();
            if (console_state == NEUROPLAY_STATE_REACTION)
                reaction_exit();
            if (console_state == NEUROPLAY_STATE_QUICKDRAW)
                quickdraw_exit();
            if (console_state == NEUROPLAY_STATE_DIRECTIONAL)
                directional_exit();

            return_to_menu();
        }

        neuroplay_current_state = console_state;

        return;
    }

    switch (console_state)
    {
        case NEUROPLAY_STATE_MENU:

            if (short_press)
            {
                launch_selected_game();
            }
            else
            {
                menu_update();
            }

            break;

        case NEUROPLAY_STATE_SNAKE:

            snake_app_update(
                delta_ms,
                short_press
            );

            break;

        case NEUROPLAY_STATE_REACTION:
            reaction_update(short_press);
            break;

        case NEUROPLAY_STATE_QUICKDRAW:
            quickdraw_update(short_press);
            break;

        case NEUROPLAY_STATE_DIRECTIONAL:
            directional_update(short_press);
            break;

        case NEUROPLAY_STATE_MEMORY:
            memory_game_update(short_press);
            break;

        case NEUROPLAY_STATE_HARDWARE_TEST:
            hardware_test_update(short_press);
            break;

        case NEUROPLAY_STATE_UNAVAILABLE:

            if (short_press)
            {
                return_to_menu();
            }

            break;

        default:

            return_to_menu();

            break;
    }

    neuroplay_current_state = console_state;
}


NeuroPlayState neuroplay_get_state(void)
{
    return console_state;
}
