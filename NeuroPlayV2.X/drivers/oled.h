
#ifndef OLED_H
#define OLED_H

#include <stdint.h>

#define OLED_ADDRESS 0x3C
#define OLED_WIDTH   128
#define OLED_HEIGHT  64

#define OLED_BLACK   0
#define OLED_WHITE   1

// Display initialization
void oled_init(void);
void oled_command(uint8_t command);

// Framebuffer operations
void oled_clear(void);
void oled_fill(uint8_t pattern);
void oled_update(void);

// Graphics primitives
void oled_draw_pixel(uint8_t x,
                     uint8_t y,
                     uint8_t color);

void oled_fill_rect(uint8_t x,
                    uint8_t y,
                    uint8_t width,
                    uint8_t height,
                    uint8_t color);

#endif
