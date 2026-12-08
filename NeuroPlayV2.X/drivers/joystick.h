#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <stdint.h>

#define JOY_X_CENTER 511
#define JOY_Y_CENTER 503
#define JOY_DEADZONE 100

#define JOY_DEBOUNCE_MS   20UL
#define JOY_LONG_PRESS_MS 2000UL

typedef enum
{
    JOY_CENTER = 0,
    JOY_UP     = 1,
    JOY_DOWN   = 2,
    JOY_LEFT   = 3,
    JOY_RIGHT  = 4
} JoystickDirection;

void joystick_init(void);

uint16_t joystick_read_x(void);
uint16_t joystick_read_y(void);
uint8_t joystick_read_button(void);

JoystickDirection joystick_get_direction(void);

void joystick_poll_button(void);

uint8_t joystick_button_pressed(void);
uint8_t joystick_button_held(void);
uint8_t joystick_button_long_pressed(void);

uint32_t joystick_button_hold_time(void);

#endif