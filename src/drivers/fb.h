#ifndef FB_H
#define FB_H

#include <stdint.h>
#include "../limine.h"

void fb_init(struct limine_framebuffer *fb);
void fb_put_pixel(uint32_t x, uint32_t y, uint32_t color);
void fb_clear(uint32_t color);
void fb_write_char(char c);
void fb_draw_glyph(char c, uint32_t x, uint32_t y);
void fb_print(const char *str);

#endif
