#include "fb.h"
#include <stddef.h>

static struct limine_framebuffer *framebuffer = NULL;

void fb_init(struct limine_framebuffer *fb) {
    framebuffer = fb;
}

void fb_put_pixel(uint32_t x, uint32_t y, uint32_t color) {

    //codition check if framebuffer is Null or x/y is out of bound (>width/height) if yes return
    if (framebuffer == NULL || x>=framebuffer->width || y>=framebuffer->height){  
      return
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

  for ( uint32_t y = 0 ; y < frambuffer->height ; y++){
    for( uint32_t x = 0 ; x < framebuffer->width ; x++)
    {
      fb_put_pixel(x,y,color );
    }
  }

}
