#include "snake.h"
#include "../system/graphics.h"
#include "../drivers/joystick.h"

#define SNAKE_MAX_LENGTH (GFX_COLS * GFX_ROWS)
#define SNAKE_START_LENGTH 3

#define SNAKE_INITIAL_INTERVAL 200
#define SNAKE_MIN_INTERVAL 70
#define SNAKE_SPEED_INCREMENT 15
#define SNAKE_FOOD_PER_LEVEL 5

typedef struct
{
    int16_t x;
    int16_t y;
} SnakeSegment;

static SnakeSegment body[SNAKE_MAX_LENGTH];
static SnakeSegment food;

static uint16_t length;
static uint16_t score;

static JoystickDirection direction;
static JoystickDirection next_direction;

static uint8_t game_over;
static uint8_t game_won;
static uint8_t turn_pending;
static uint8_t food_active;

// Cache HUD values to avoid unnecessary framebuffer updates.
static uint16_t previous_score;
static uint8_t previous_level;

// The LFSR requires a nonzero seed. Preserve its state
// between restarts to vary successive food sequences.
static uint16_t rng_state = 0xACE1;

// Retained for hardware validation through MPLAB Watches.
volatile JoystickDirection snake_input;
volatile JoystickDirection snake_current_direction;


static uint16_t snake_random(void)
{
    uint16_t bit;

    // A 16-bit linear feedback shift register provides
    // pseudorandom values with minimal memory overhead.
    bit = rng_state & 1u;

    rng_state >>= 1;

    if (bit)
    {
        rng_state ^= 0xB400u;
    }

    return rng_state;
}


static uint8_t snake_occupies(int16_t x, int16_t y)
{
    uint16_t i;

    for (i = 0; i < length; i++)
    {
        if (body[i].x == x && body[i].y == y)
        {
            return 1;
        }
    }

    return 0;
}


static void snake_spawn_food(void)
{
    uint16_t free_cells;
    uint16_t target;

    int16_t x;
    int16_t y;

    // Prevent modulo by zero when the board is full.
    if (length >= SNAKE_MAX_LENGTH)
    {
        game_won = 1;
        game_over = 1;
        food_active = 0;

        return;
    }

    free_cells = SNAKE_MAX_LENGTH - length;
    target = snake_random() % free_cells;

    // Select the nth unoccupied cell rather than repeatedly
    // generating random coordinates. This guarantees
    // termination even when the board is nearly full.
    for (y = 0; y < GFX_ROWS; y++)
    {
        for (x = 0; x < GFX_COLS; x++)
        {
            if (!snake_occupies(x, y))
            {
                if (target == 0)
                {
                    food.x = x;
                    food.y = y;
                    food_active = 1;

                    return;
                }

                target--;
            }
        }
    }
}


void snake_init(void)
{
    uint16_t i;

    length = SNAKE_START_LENGTH;
    score = 0;

    direction = JOY_RIGHT;
    next_direction = JOY_RIGHT;

    game_over = 0;
    game_won = 0;
    turn_pending = 0;
    food_active = 0;

    // Invalidate cached statistics so the HUD is redrawn
    // after every restart, even if the previous score was zero.
    previous_score = 0xFFFF;
    previous_level = 0;

    snake_input = JOY_CENTER;
    snake_current_direction = JOY_RIGHT;

    // body[0] is the head. The remaining segments extend
    // left so the initial movement direction is valid.
    for (i = 0; i < length; i++)
    {
        body[i].x = GFX_COLS / 2 - i;
        body[i].y = GFX_ROWS / 2;
    }

    snake_spawn_food();

    gfx_clear();
    gfx_draw_border();
    snake_draw();
}


void snake_process_input(void)
{
    JoystickDirection input;

    input = joystick_get_direction();
    snake_input = input;

    // Allow only one queued turn per movement interval.
    // Otherwise, two rapid turns could reverse the snake
    // into its own body before its position advances.
    if (game_over || turn_pending)
        return;

    switch (input)
    {
        case JOY_UP:

            if (direction != JOY_DOWN &&
                direction != JOY_UP)
            {
                next_direction = JOY_UP;
                turn_pending = 1;
            }

            break;

        case JOY_DOWN:

            if (direction != JOY_UP &&
                direction != JOY_DOWN)
            {
                next_direction = JOY_DOWN;
                turn_pending = 1;
            }

            break;

        case JOY_LEFT:

            if (direction != JOY_RIGHT &&
                direction != JOY_LEFT)
            {
                next_direction = JOY_LEFT;
                turn_pending = 1;
            }

            break;

        case JOY_RIGHT:

            if (direction != JOY_LEFT &&
                direction != JOY_RIGHT)
            {
                next_direction = JOY_RIGHT;
                turn_pending = 1;
            }

            break;

        case JOY_CENTER:

            // Releasing the joystick does not interrupt
            // the snake's automatic movement.
            break;
    }
}


void snake_update(void)
{
    SnakeSegment new_head;

    uint16_t i;
    uint16_t collision_limit;

    uint8_t eating;

    if (game_over)
        return;

    direction = next_direction;
    snake_current_direction = direction;

    turn_pending = 0;

    // Calculate the prospective position before modifying
    // the body so a collision preserves the last valid state.
    new_head = body[0];

    switch (direction)
    {
        case JOY_UP:
            new_head.y--;
            break;

        case JOY_DOWN:
            new_head.y++;
            break;

        case JOY_LEFT:
            new_head.x--;
            break;

        case JOY_RIGHT:
            new_head.x++;
            break;

        case JOY_CENTER:
            break;
    }

    if (new_head.x < 0 ||
        new_head.x >= GFX_COLS ||
        new_head.y < 0 ||
        new_head.y >= GFX_ROWS)
    {
        game_over = 1;

        return;
    }

    eating = food_active &&
             new_head.x == food.x &&
             new_head.y == food.y;

    // The tail remains occupied when growing but vacates
    // its current cell during normal movement.
    collision_limit = eating ? length : length - 1;

    for (i = 0; i < collision_limit; i++)
    {
        if (new_head.x == body[i].x &&
            new_head.y == body[i].y)
        {
            game_over = 1;

            return;
        }
    }

    if (eating)
    {
        // Increase length before shifting the body so
        // the existing tail is retained.
        length++;
        score++;
    }
    else
    {
        // Erase only the departing tail to preserve
        // the border and minimize display updates.
        gfx_draw_cell(
            body[length - 1].x,
            body[length - 1].y,
            GFX_BLACK
        );
    }

    // Shift backward to avoid overwriting segment
    // coordinates before they have been copied.
    for (i = length - 1; i > 0; i--)
    {
        body[i] = body[i - 1];
    }

    body[0] = new_head;

    if (eating)
    {
        food_active = 0;

        if (length >= SNAKE_MAX_LENGTH)
        {
            game_won = 1;
            game_over = 1;
        }
        else
        {
            snake_spawn_food();
        }
    }
}


void snake_draw(void)
{
    uint16_t i;
    uint8_t level = snake_get_level();

    // Draw body segments separately from the head.
    // This avoids unnecessarily filling the hollow center
    // of the head during every rendering operation.
    for (i = 1; i < length; i++)
    {
        gfx_draw_cell(
            body[i].x,
            body[i].y,
            GFX_WHITE
        );
    }

    gfx_draw_cell(
        body[0].x,
        body[0].y,
        GFX_WHITE
    );

    // A hollow center distinguishes the head on a
    // monochrome display.
    gfx_draw_cell_inset(
        body[0].x,
        body[0].y,
        2,
        GFX_BLACK
    );

    // Food is smaller than a body segment and remains
    // continuously visible rather than blinking.
    if (food_active)
    {
        gfx_draw_cell_inset(
            food.x,
            food.y,
            2,
            GFX_WHITE
        );
    }

    if (score != previous_score ||
        level != previous_level)
    {
        gfx_draw_hud(score, level);

        previous_score = score;
        previous_level = level;
    }

    // Batch drawing operations before transferring dirty
    // framebuffer pages to minimize I2C communication.
    gfx_update();
}


uint8_t snake_is_game_over(void)
{
    return game_over;
}


uint8_t snake_is_won(void)
{
    return game_won;
}


uint16_t snake_get_score(void)
{
    return score;
}


uint16_t snake_get_length(void)
{
    return length;
}


uint8_t snake_get_level(void)
{
    return 1 + score / SNAKE_FOOD_PER_LEVEL;
}


uint16_t snake_get_interval(void)
{
    int16_t interval;

    interval = SNAKE_INITIAL_INTERVAL -
        ((int16_t)snake_get_level() - 1) *
        SNAKE_SPEED_INCREMENT;

    // Bound the movement interval before converting to an
    // unsigned value to prevent negative intervals wrapping.
    if (interval < SNAKE_MIN_INTERVAL)
    {
        interval = SNAKE_MIN_INTERVAL;
    }

    return (uint16_t)interval;
}