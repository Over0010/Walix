#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "limine.h"
#include "serial.h"
#include "drivers/fb.h"
// Pin Limine base revision to 2
__attribute__((used, section(".requests")))
static volatile LIMINE_BASE_REVISION(2);

// Request a linear pixel framebuffer from Limine
__attribute__((used, section(".requests")))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST,
    .revision = 0
};

// Required freestanding memory routines (GCC may emit calls implicitly)
void *memcpy(void *dest, const void *src, size_t n) {
    uint8_t *pdest = (uint8_t *)dest;
    const uint8_t *psrc = (const uint8_t *)src;
    for (size_t i = 0; i < n; i++) pdest[i] = psrc[i];
    return dest;
}

void *memset(void *s, int c, size_t n) {
    uint8_t *p = (uint8_t *)s;
    for (size_t i = 0; i < n; i++) p[i] = (uint8_t)c;
    return s;
}

void *memmove(void *dest, const void *src, size_t n) {
    uint8_t *pdest = (uint8_t *)dest;
    const uint8_t *psrc = (const uint8_t *)src;
    if (src > dest) {
        for (size_t i = 0; i < n; i++) pdest[i] = psrc[i];
    } else if (src < dest) {
        for (size_t i = n; i > 0; i--) pdest[i - 1] = psrc[i - 1];
    }
    return dest;
}

int memcmp(const void *s1, const void *s2, size_t n) {
    const uint8_t *p1 = (const uint8_t *)s1;
    const uint8_t *p2 = (const uint8_t *)s2;
    for (size_t i = 0; i < n; i++) {
        if (p1[i] != p2[i]) return p1[i] < p2[i] ? -1 : 1;
    }
    return 0;
}

static void hcf(void) {
    for (;;) asm volatile ("cli; hlt");
}

void _start(void) {
    // Ensure the bootloader understood our base revision
    if (LIMINE_BASE_REVISION_SUPPORTED == false) {
        hcf();
    }

    // Ensure we received a valid framebuffer
    if (framebuffer_request.response == NULL ||
        framebuffer_request.response->framebuffer_count < 1) {
        hcf();
    }

    struct limine_framebuffer *fb = framebuffer_request.response->framebuffers[0];
    volatile uint32_t *fb_ptr = fb->address;

    fb_init(fb);
    fb_clear(0x00000000);          // Clear screen to black
    fb_draw_glyph('K', 100, 100);// Draw 'K' at pixel (100, 100)
    fb_print("qwertyuiopasdfghklzxcvbnm\n");    

    if (serial_init()) {
      serial_print("COM1 initialized successfully!\n");
      serial_print("Hello from Ring 0!\n");
    }

    hcf();
}
