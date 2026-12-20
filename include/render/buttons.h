#ifndef BUTTONS_H
#define BUTTONS_H

#include "render/renderer.h"

typedef enum { BUTTON_NONE, BUTTON_SCRAMBLE, BUTTON_SOLVE } Button;

void   buttons_draw(const Renderer *r, int width, int height);  /* window size */
Button buttons_at(double x, double y);      /* which button is under the mouse */

#endif
