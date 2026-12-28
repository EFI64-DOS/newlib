// SPDX-License-Identifier: GPL-2.0-only
#ifndef EFI64DOS_H
#define EFI64DOS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Printable keys use unshifted US ASCII. The same key ID is sent on
// press and release, independent of Caps Lock or Shift.
enum {
    KBD_BACKSPACE = 8, KBD_TAB = 9, KBD_ENTER = 13, KBD_ESCAPE = 27,
    KBD_SPACE = 32,
    KBD_UP = 128, KBD_DOWN, KBD_LEFT, KBD_RIGHT,
    KBD_HOME, KBD_END, KBD_PAGE_UP, KBD_PAGE_DOWN, KBD_INSERT, KBD_DELETE,
    KBD_LSHIFT, KBD_RSHIFT, KBD_LCTRL, KBD_RCTRL, KBD_LALT, KBD_RALT,
    KBD_CAPS_LOCK, KBD_NUM_LOCK, KBD_SCROLL_LOCK, KBD_PRINT_SCREEN, KBD_PAUSE,
    KBD_F1, KBD_F2, KBD_F3, KBD_F4, KBD_F5, KBD_F6,
    KBD_F7, KBD_F8, KBD_F9, KBD_F10, KBD_F11, KBD_F12,
    KBD_KP0, KBD_KP1, KBD_KP2, KBD_KP3, KBD_KP4, KBD_KP5,
    KBD_KP6, KBD_KP7, KBD_KP8, KBD_KP9, KBD_KP_ENTER, KBD_KP_DOT,
    KBD_KP_PLUS, KBD_KP_MINUS, KBD_KP_MULTIPLY, KBD_KP_DIVIDE
};

typedef struct {
    uint8_t key;
    uint8_t pressed; // 1 for down, 0 for up
} KbdEvent;

// Never waits. Returns 1 for an event, 0 when empty, -1 on invalid output.
int kbd_poll_event(KbdEvent *event);
int edos_tty_raw(int enabled);
// Resume the interrupted thread from its most recent saved kernel frame.
int sigreturn(void);

// Native screen coordinates, top left origin. Colors are 0x00RRGGBB.
// Drawing is clipped to the screen. An unavailable screen has size 0 x 0.
uint32_t fb_width(void);
uint32_t fb_height(void);
void fb_clear(uint32_t rgb);
void fb_pixel(int x, int y, uint32_t rgb);
void fb_fill_rect(int x, int y, uint32_t width, uint32_t height, uint32_t rgb);
// Source pixels are packed in rows of width elements, top row first.
void fb_blit(int x, int y, uint32_t width, uint32_t height, const uint32_t *pixels);

#ifdef __cplusplus
}
#endif
#endif
