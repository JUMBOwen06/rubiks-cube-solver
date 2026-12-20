#ifndef RENDERER_H
#define RENDERER_H

#include "cube.h"
#include "render/camera.h"
#include "render/mesh.h"

typedef struct {
    unsigned int shader;
    Mesh square;
    int camera_slot, place_slot, color_slot;    /* where the shader inputs live */
} Renderer;

int  renderer_init(Renderer *r);    /* 0 on success */
void renderer_draw(const Renderer *r, const Cube *cube, const Camera *cam, float aspect);
void renderer_destroy(Renderer *r);

#endif
