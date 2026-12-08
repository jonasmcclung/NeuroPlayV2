#include "neuroplay.h"
#include "menu.h"

#include "../drivers/joystick.h"
#include "../games/snake_app.h"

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

        case MENU_STOP_THE_WATCH:
        case MENU_MEMORY_GAME:

            // Reserve menu entries without introducing
            // dependencies on unfinished teammate code.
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
    short_press_count = 0;
    long_press_count = 0;

    return_to_menu();

    neuroplay_current_state = console_state;
}


void neuroplay_update(uint16_t delta_ms)
{
    uint8_t short_press;
    uint8_t long_press;

    // The console exclusively owns button polling and
    // event consumption. Games receive events rather
    // than competing for access to the button driver.
    joystick_poll_button();

    short_press = joystick_button_pressed();
    long_press = joystick_button_long_pressed();

    if (short_press)
        short_press_count++;

    if (long_press)
        long_press_count++;

    // Global exit takes priority over game-specific input.
    // Returning immediately prevents the exit event from
    // also launching a game from the newly displayed menu.
    if (long_press)
    {
        if (console_state != NEUROPLAY_STATE_MENU)
        {
            return_to_menu();
        }

        neuroplay_current_state = console_state;

        return;
    }

    switch (console_state)
    {
        case NEUROPLAY_STATE_MENU:

            // Launch the displayed selection before
            // processing any simultaneous axis movement.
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