#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <stdint.h>

#define GFX_COLS 20
#define GFX_ROWS 8

#define GFX_BLACK 0
#define GFX_WHITE 1

void gfx_init(void);
void gfx_clear(void);
void gfx_update(void);

void gfx_draw_cell(int16_t x,
                   int16_t y,
                   uint8_t color);

void gfx_fill_rect(int16_t x,
                   int16_t y,
                   uint8_t width,
                   uint8_t height,
                   uint8_t color);

void gfx_draw_border(void);
void gfx_draw_screen_border(void);

void gfx_draw_cell_inset(int16_t x,
                         int16_t y,
                         uint8_t inset,
                         uint8_t color);

void gfx_draw_text(uint16_t x,
                   uint16_t y,
                   const char *text);

void gfx_draw_hud(uint16_t score,
                  uint8_t level);

#endif
