#include "fb.h"
#include "font.h"
#include <stddef.h>

#define FONT_WIDTH 8
#define FONT_HEIGHT 16

static uint32_t fg_color =  0x00FFFFFF;
static uint32_t bg_color =  0x00000000;


static struct limine_framebuffer *framebuffer = NULL;
static uint32_t cursor_x = 0;
static uint32_t cursor_y = 0;

void fb_init(struct limine_framebuffer *fb) {
    framebuffer = fb;
}

void fb_put_pixel(uint32_t x, uint32_t y, uint32_t color) {

    //codition check if framebuffer is Null or x/y is out of bound (>width/height) if yes return
    if (framebuffer == NULL || x>=framebuffer->width || y>=framebuffer->height){  
      return;
    }
    volatile uint32_t *fb_ptr = (volatile uint32_t *)framebuffer->address;

    uint32_t stride = framebuffer->pitch /4; //calculate stride
    // Convert 2D pixel coordinate (x, y) into a 1D index in video memory then write the 32 bit color value into the pixel slot on screen.
    fb_ptr[y * stride + x] = color; 
}

void fb_clear(uint32_t color) {

  if (framebuffer == NULL){
    return;
  }

  for ( uint32_t y = 0 ; y < framebuffer->height ; y++){
    for( uint32_t x = 0 ; x < framebuffer->width ; x++)
    {
      fb_put_pixel(x,y,color );
    }
  }

}

void fb_draw_glyph(char c, uint32_t x, uint32_t y) {
    const uint8_t *glyph = font8x16[(uint8_t)c];

    for (uint32_t cy = 0 ; cy < FONT_HEIGHT ; cy++ ){

      for (uint32_t cx = 0 ; cx < FONT_WIDTH ; cx++ ){

        uint8_t bit = (glyph[cy] >> (7 - cx)) & 1;
        fb_put_pixel(x+cx , y+cy , bit ? fg_color : bg_color);
      }
    }
}

void fb_write_char(char c) {
    
    if (framebuffer == NULL){
      return;
    }
    
    if( c == '\n'){

      cursor_x = 0;
      cursor_y += FONT_HEIGHT; //move down to

    }else{

      fb_draw_glyph(c, cursor_x, cursor_y);
      cursor_x += FONT_WIDTH;

    }

    if ( cursor_x + FONT_WIDTH > framebuffer->width){

      cursor_x = 0;
      cursor_y += FONT_HEIGHT; //move down


    }
}

void fb_print(const char *str) {
    size_t i = 0;
    while (str[i] != '\0') {
        fb_write_char(str[i]);
        i++;
    }
}
