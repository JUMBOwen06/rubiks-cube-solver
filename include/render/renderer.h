#ifndef RENDERER_H
#define RENDERER_H

#include "cube.h"
#include "render/camera.h"
#include "render/mesh.h"

/* colours after the six faces, same order as COLORS in cube.frag */
enum { COLOR_PLASTIC = NUM_FACES, COLOR_BUTTON, COLOR_TEXT };

typedef struct {
    unsigned int shader;
    Mesh square;
    int camera_slot, place_slot, color_slot;    /* where the shader inputs live */
} Renderer;

int  renderer_init(Renderer *r);    /* 0 on success */
/* draws the cube with one layer turned by angle (radians, 0 = not turning) */
void renderer_draw(const Renderer *r, const Cube *cube, const Camera *cam, float aspect,
                   Face layer, float angle);
/* flat drawing on top of the cube: call begin_2d, then rect in window pixels from the top left */
void renderer_begin_2d(const Renderer *r, int width, int height);
void renderer_rect(const Renderer *r, int x, int y, int w, int h, int color);
void renderer_destroy(Renderer *r);

#endif
