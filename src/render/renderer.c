#include <glad/gl.h>
#include "render/renderer.h"
#include "render/shader.h"

#define STICKER_SIZE 0.88f      /* 1 would leave no black gap between stickers */
#define STICKER_LIFT 0.01f      /* how far stickers sit above the black plastic */
#define BLACK        NUM_FACES  /* the colour after the six faces in cube.frag */

/* x = right, y = up, z = toward you. For someone looking straight at a face:
 * which way its columns go, which way is up, and which way it points */
static const struct { float right[3], up[3], out[3]; } SIDES[NUM_FACES] = {
    [FACE_U] = {{ 1, 0,  0}, {0, 0, -1}, { 0,  1,  0}},
    [FACE_D] = {{ 1, 0,  0}, {0, 0,  1}, { 0, -1,  0}},
    [FACE_F] = {{ 1, 0,  0}, {0, 1,  0}, { 0,  0,  1}},
    [FACE_B] = {{-1, 0,  0}, {0, 1,  0}, { 0,  0, -1}},
    [FACE_L] = {{ 0, 0,  1}, {0, 1,  0}, {-1,  0,  0}},
    [FACE_R] = {{ 0, 0, -1}, {0, 1,  0}, { 1,  0,  0}}
};

int renderer_init(Renderer *r) {
    r->shader = shader_load("shaders/cube.vert", "shaders/cube.frag");
    if (!r->shader) return -1;
    r->camera_slot = glGetUniformLocation(r->shader, "camera");
    r->place_slot  = glGetUniformLocation(r->shader, "place");
    r->color_slot  = glGetUniformLocation(r->shader, "color_index");

    /* a square is two triangles */
    const float points[] = {
        -0.5f, -0.5f, 0.0f,    0.5f, -0.5f, 0.0f,    0.5f,  0.5f, 0.0f,
        -0.5f, -0.5f, 0.0f,    0.5f,  0.5f, 0.0f,   -0.5f,  0.5f, 0.0f
    };
    mesh_create(&r->square, points, 6);

    glEnable(GL_DEPTH_TEST);    /* near things cover far ones */
    return 0;
}

/* draw the square at sticker i of a face */
static void draw_square(const Renderer *r, int face, int i, float size, float lift, int color) {
    float across = (float)(i % 3 - 1);      /* column: -1, 0, 1 */
    float above  = (float)(1 - i / 3);      /* row:     1, 0, -1 */

    /* turns the flat square to lie on its face, then moves it into place */
    float place[4][4] = {{0}};
    for (int k = 0; k < 3; k++) {
        float right = SIDES[face].right[k], up = SIDES[face].up[k], out = SIDES[face].out[k];
        place[k][0] = right * size;
        place[k][1] = up * size;
        place[k][2] = out;
        place[k][3] = right * across + up * above + out * (1.5f + lift);
    }
    place[3][3] = 1;

    glUniformMatrix4fv(r->place_slot, 1, GL_TRUE, &place[0][0]);    /* GL_TRUE: row by row */
    glUniform1i(r->color_slot, color);
    mesh_draw(&r->square);
}

void renderer_draw(const Renderer *r, const Cube *cube, const Camera *cam, float aspect) {
    float camera[16];
    camera_matrix(cam, aspect, camera);

    glUseProgram(r->shader);
    glUniformMatrix4fv(r->camera_slot, 1, GL_TRUE, camera);

    for (int f = 0; f < NUM_FACES; f++)
        for (int i = 0; i < 9; i++) {
            draw_square(r, f, i, 1.0f, 0.0f, BLACK);
            draw_square(r, f, i, STICKER_SIZE, STICKER_LIFT, cube->stickers[f][i]);
        }
}

void renderer_destroy(Renderer *r) {
    mesh_destroy(&r->square);
    glDeleteProgram(r->shader);
}
