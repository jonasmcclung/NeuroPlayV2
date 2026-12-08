#include "graphics.h"
#include "../drivers/oled.h"

// Reserve space for statistics above the playing field
// and a one-pixel border outside the logical game grid.
#define HUD_HEIGHT 14
#define BORDER_SIZE 1

#define SCALE_X \
    ((OLED_WIDTH - 2 * BORDER_SIZE) / GFX_COLS)

#define SCALE_Y \
    ((OLED_HEIGHT - HUD_HEIGHT - 2 * BORDER_SIZE) \
    / GFX_ROWS)

// Use the smaller scaling factor to maintain square cells
// regardless of the physical display's aspect ratio.
#define CELL_SIZE \
    ((SCALE_X < SCALE_Y) ? SCALE_X : SCALE_Y)

#define BOARD_WIDTH  (GFX_COLS * CELL_SIZE)
#define BOARD_HEIGHT (GFX_ROWS * CELL_SIZE)

#define OFFSET_X \
    ((OLED_WIDTH - BOARD_WIDTH) / 2)

#define OFFSET_Y \
    (HUD_HEIGHT + \
    (OLED_HEIGHT - HUD_HEIGHT - BOARD_HEIGHT) / 2)

#if CELL_SIZE < 1
#error Display is too small for the game grid
#endif

// Each glyph occupies three columns and five rows.
// The lowest three bits of each byte represent one row,
// allowing all 36 alphanumeric glyphs to use only 180 bytes.
static const uint8_t font[36][5] =
{
    // Digits 0-9
    {7, 5, 5, 5, 7},
    {2, 6, 2, 2, 7},
    {7, 1, 7, 4, 7},
    {7, 1, 7, 1, 7},
    {5, 5, 7, 1, 1},
    {7, 4, 7, 1, 7},
    {7, 4, 7, 5, 7},
    {7, 1, 2, 2, 2},
    {7, 5, 7, 5, 7},
    {7, 5, 7, 1, 7},

    // Uppercase letters A-Z
    {2, 5, 7, 5, 5},
    {6, 5, 6, 5, 6},
    {7, 4, 4, 4, 7},
    {6, 5, 5, 5, 6},
    {7, 4, 6, 4, 7},
    {7, 4, 6, 4, 4},
    {7, 4, 5, 5, 7},
    {5, 5, 7, 5, 5},
    {7, 2, 2, 2, 7},
    {1, 1, 1, 5, 7},
    {5, 5, 6, 5, 5},
    {4, 4, 4, 4, 7},
    {5, 7, 7, 5, 5},
    {5, 7, 7, 7, 5},
    {7, 5, 5, 5, 7},
    {7, 5, 7, 4, 4},
    {7, 5, 5, 7, 1},
    {6, 5, 6, 5, 5},
    {7, 4, 7, 1, 7},
    {7, 2, 2, 2, 2},
    {5, 5, 5, 5, 7},
    {5, 5, 5, 5, 2},
    {5, 5, 7, 7, 5},
    {5, 5, 2, 5, 5},
    {5, 5, 2, 2, 2},
    {7, 1, 2, 4, 7}
};


void gfx_init(void)
{
    oled_init();
}


void gfx_clear(void)
{
    oled_clear();
}


void gfx_update(void)
{
    oled_update();
}


void gfx_draw_cell(int16_t x,
                   int16_t y,
                   uint8_t color)
{
    uint16_t pixel_x;
    uint16_t pixel_y;

    if (x < 0 || x >= GFX_COLS ||
        y < 0 || y >= GFX_ROWS)
    {
        return;
    }

    // Convert logical coordinates into physical pixels.
    // Game code remains independent of display resolution.
    pixel_x = OFFSET_X + x * CELL_SIZE;
    pixel_y = OFFSET_Y + y * CELL_SIZE;

    oled_fill_rect(
        pixel_x,
        pixel_y,
        CELL_SIZE,
        CELL_SIZE,
        color ? OLED_WHITE : OLED_BLACK
    );
}


void gfx_fill_rect(int16_t x,
                   int16_t y,
                   uint8_t width,
                   uint8_t height,
                   uint8_t color)
{
    int16_t row;
    int16_t col;

    for (row = y; row < y + height; row++)
    {
        for (col = x; col < x + width; col++)
        {
            gfx_draw_cell(col, row, color);
        }
    }
}


void gfx_draw_border(void)
{
    // Place the border outside the playable grid so
    // existing game coordinates and collision rules remain valid.

    oled_fill_rect(
        OFFSET_X - 1,
        OFFSET_Y - 1,
        BOARD_WIDTH + 2,
        1,
        OLED_WHITE
    );

    oled_fill_rect(
        OFFSET_X - 1,
        OFFSET_Y + BOARD_HEIGHT,
        BOARD_WIDTH + 2,
        1,
        OLED_WHITE
    );

    oled_fill_rect(
        OFFSET_X - 1,
        OFFSET_Y - 1,
        1,
        BOARD_HEIGHT + 2,
        OLED_WHITE
    );

    oled_fill_rect(
        OFFSET_X + BOARD_WIDTH,
        OFFSET_Y - 1,
        1,
        BOARD_HEIGHT + 2,
        OLED_WHITE
    );
}


void gfx_draw_cell_inset(int16_t x,
                         int16_t y,
                         uint8_t inset,
                         uint8_t color)
{
    uint16_t pixel_x;
    uint16_t pixel_y;
    uint16_t size;

    if (x < 0 || x >= GFX_COLS ||
        y < 0 || y >= GFX_ROWS)
    {
        return;
    }

    // Reduce the inset on smaller displays rather than
    // allowing the rectangle dimensions to underflow.
    if (2u * inset >= CELL_SIZE)
    {
        inset = (CELL_SIZE - 1) / 2;
    }

    pixel_x = OFFSET_X + x * CELL_SIZE + inset;
    pixel_y = OFFSET_Y + y * CELL_SIZE + inset;

    size = CELL_SIZE - 2u * inset;

    oled_fill_rect(
        pixel_x,
        pixel_y,
        size,
        size,
        color ? OLED_WHITE : OLED_BLACK
    );
}


static void gfx_draw_char(uint16_t x,
                          uint16_t y,
                          char character)
{
    uint8_t row;
    uint8_t col;
    uint8_t pattern;

    int16_t index = -1;

    if (character >= '0' && character <= '9')
    {
        index = character - '0';
    }
    else if (character >= 'A' &&
             character <= 'Z')
    {
        index = character - 'A' + 10;
    }

    for (row = 0; row < 5; row++)
    {
        pattern = 0;

        if (index >= 0)
        {
            pattern = font[index][row];
        }
        else if (character == ':')
        {
            if (row == 1 || row == 3)
            {
                pattern = 2;
            }
        }

        // Read glyph bits from most significant to least
        // significant so characters render left to right.
        for (col = 0; col < 3; col++)
        {
            if (x + col < OLED_WIDTH &&
                y + row < OLED_HEIGHT)
            {
                oled_draw_pixel(
                    x + col,
                    y + row,
                    (pattern & (4u >> col)) ?
                        OLED_WHITE : OLED_BLACK
                );
            }
        }
    }
}


void gfx_draw_text(uint16_t x,
                   uint16_t y,
                   const char *text)
{
    while (*text && x < OLED_WIDTH)
    {
        gfx_draw_char(x, y, *text);

        // Three-pixel glyph width plus one blank column
        // provides separation between adjacent characters.
        x += 4;
        text++;
    }
}


static void gfx_draw_number(uint16_t x,
                            uint16_t y,
                            uint16_t value)
{
    char digits[5];
    uint8_t count = 0;

    // Extract decimal digits without sprintf to avoid
    // unnecessary formatted-I/O overhead on the PIC24.
    // Five digits cover the full uint16_t range.
    do
    {
        digits[count++] = '0' + value % 10;
        value /= 10;
    }
    while (value && count < sizeof(digits));

    // Digits are extracted least-significant first,
    // so render them in reverse order.
    while (count > 0)
    {
        gfx_draw_char(x, y, digits[--count]);
        x += 4;
    }
}


void gfx_draw_hud(uint16_t score,
                  uint8_t level)
{
    // Clear only the statistics area so shorter numeric
    // values cannot leave old digits on the display.
    // The playfield and border remain untouched.
    oled_fill_rect(
        0,
        0,
        OLED_WIDTH,
        HUD_HEIGHT,
        OLED_BLACK
    );

    gfx_draw_text(4, 4, "SCORE:");
    gfx_draw_number(32, 4, score);

    gfx_draw_text(OLED_WIDTH - 32, 4, "LV:");
    gfx_draw_number(OLED_WIDTH - 16, 4, level);
}