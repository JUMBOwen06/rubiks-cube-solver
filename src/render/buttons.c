#include <string.h>
#include "render/buttons.h"

#define PIXEL 3     /* size of one dot of a letter */

static const struct { Button id; const char *label; int x, y, w, h; } BUTTONS[] = {
    {BUTTON_SCRAMBLE, "SCRAMBLE", 20,  20, 176, 45},
    {BUTTON_SOLVE,    "SOLVE",    208, 20, 122, 45}
};
enum { NUM_BUTTONS = sizeof BUTTONS / sizeof BUTTONS[0] };

/* 5x7 dot letters, one number per row, leftmost dot = 16.
 * shortcut: only the letters the labels use, add more for new labels */
static const unsigned char LETTERS[26][7] = {
    ['A' - 'A'] = {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11},
    ['B' - 'A'] = {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E},
    ['C' - 'A'] = {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E},
    ['E' - 'A'] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F},
    ['L' - 'A'] = {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F},
    ['M' - 'A'] = {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11},
    ['O' - 'A'] = {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E},
    ['R' - 'A'] = {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11},
    ['S' - 'A'] = {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E},
    ['V' - 'A'] = {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04}
};

static void draw_text(const Renderer *r, const char *text, int x, int y) {
    for (; *text; text++, x += 6 * PIXEL)
        for (int row = 0; row < 7; row++)
            for (int col = 0; col < 5; col++)
                if (LETTERS[*text - 'A'][row] & (16 >> col))
                    renderer_rect(r, x + col * PIXEL, y + row * PIXEL, PIXEL, PIXEL, COLOR_TEXT);
}

void buttons_draw(const Renderer *r, int width, int height) {
    renderer_begin_2d(r, width, height);
    for (int i = 0; i < NUM_BUTTONS; i++) {
        int text_w = ((int)strlen(BUTTONS[i].label) * 6 - 1) * PIXEL;
        renderer_rect(r, BUTTONS[i].x, BUTTONS[i].y, BUTTONS[i].w, BUTTONS[i].h, COLOR_BUTTON);
        draw_text(r, BUTTONS[i].label, BUTTONS[i].x + (BUTTONS[i].w - text_w) / 2,
                  BUTTONS[i].y + (BUTTONS[i].h - 7 * PIXEL) / 2);
    }
}

Button buttons_at(double x, double y) {
    for (int i = 0; i < NUM_BUTTONS; i++)
        if (x >= BUTTONS[i].x && x < BUTTONS[i].x + BUTTONS[i].w &&
            y >= BUTTONS[i].y && y < BUTTONS[i].y + BUTTONS[i].h)
            return BUTTONS[i].id;
    return BUTTON_NONE;
}
