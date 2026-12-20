#include <math.h>
#include <glad/gl.h>
#include "render/renderer.h"
#include "render/shader.h"

#define STICKER_SIZE 0.88f      /* 1 would leave no black gap between stickers */
#define STICKER_LIFT 0.01f      /* how far stickers sit above the black plastic */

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

    return 0;
}

static float dot(const float a[3], const float b[3]) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* turn v around a face's axis; a positive angle is counter-clockwise looking at the face */
static void rotate(float v[3], const float axis[3], float angle) {
    float along = dot(axis, v), c = cosf(angle), s = sinf(angle);
    float cross[3] = {
        axis[1] * v[2] - axis[2] * v[1],
        axis[2] * v[0] - axis[0] * v[2],
        axis[0] * v[1] - axis[1] * v[0]
    };
    for (int k = 0; k < 3; k++)
        v[k] = axis[k] * along * (1 - c) + v[k] * c + cross[k] * s;
}

static void draw_square(const Renderer *r, const float place[16], int color) {
    glUniformMatrix4fv(r->place_slot, 1, GL_TRUE, place);   /* GL_TRUE: row by row */
    glUniform1i(r->color_slot, color);
    mesh_draw(&r->square);
}

/* draw a square facing the same way as a side, centred on pos, turned around layer's axis */
static void draw_on_side(const Renderer *r, int side, const float pos[3], float size, int color,
                         Face layer, float angle) {
    float right[3], up[3], out[3], centre[3];
    for (int k = 0; k < 3; k++) {
        right[k]  = SIDES[side].right[k];
        up[k]     = SIDES[side].up[k];
        out[k]    = SIDES[side].out[k];
        centre[k] = pos[k];
    }
    rotate(right, SIDES[layer].out, angle);
    rotate(up, SIDES[layer].out, angle);
    rotate(out, SIDES[layer].out, angle);
    rotate(centre, SIDES[layer].out, angle);

    float place[16] = {0};
    for (int k = 0; k < 3; k++) {
        place[k * 4 + 0] = right[k] * size;
        place[k * 4 + 1] = up[k] * size;
        place[k * 4 + 2] = out[k];
        place[k * 4 + 3] = centre[k];
    }
    place[15] = 1;
    draw_square(r, place, color);
}

void renderer_draw(const Renderer *r, const Cube *cube, const Camera *cam, float aspect,
                   Face layer, float angle) {
    float camera[16];
    camera_matrix(cam, aspect, camera);

    glEnable(GL_DEPTH_TEST);    /* near things cover far ones */
    glUseProgram(r->shader);
    glUniformMatrix4fv(r->camera_slot, 1, GL_TRUE, camera);

    for (int f = 0; f < NUM_FACES; f++)
        for (int i = 0; i < 9; i++) {
            float across = (float)(i % 3 - 1);      /* column: -1, 0, 1 */
            float above  = (float)(1 - i / 3);      /* row:     1, 0, -1 */
            float plastic[3], sticker[3];
            for (int k = 0; k < 3; k++) {
                plastic[k] = SIDES[f].right[k] * across + SIDES[f].up[k] * above + SIDES[f].out[k] * 1.5f;
                sticker[k] = plastic[k] + SIDES[f].out[k] * STICKER_LIFT;
            }
            /* the turning layer is everything past the first cut, 0.5 from the middle */
            float turn = dot(plastic, SIDES[layer].out) > 0.5f ? angle : 0;
            draw_on_side(r, f, plastic, 1.0f, COLOR_PLASTIC, layer, turn);
            draw_on_side(r, f, sticker, STICKER_SIZE, cube->stickers[f][i], layer, turn);
        }

    /* close both sides of the cut, or you could see inside the cube mid-turn */
    float cut[3];
    for (int k = 0; k < 3; k++) cut[k] = SIDES[layer].out[k] * 0.5f;
    draw_on_side(r, layer, cut, 3.0f, COLOR_PLASTIC, layer, 0);
    draw_on_side(r, layer, cut, 3.0f, COLOR_PLASTIC, layer, angle);
}

void renderer_begin_2d(const Renderer *r, int width, int height) {
    /* pixels from the top left -> OpenGL's -1 to 1 */
    const float flat[16] = {
        2.0f / (float)width, 0, 0, -1,
        0, -2.0f / (float)height, 0, 1,
        0, 0, 1, 0,
        0, 0, 0, 1
    };
    glDisable(GL_DEPTH_TEST);   /* always on top */
    glUseProgram(r->shader);
    glUniformMatrix4fv(r->camera_slot, 1, GL_TRUE, flat);
}

void renderer_rect(const Renderer *r, int x, int y, int w, int h, int color) {
    const float place[16] = {
        (float)w, 0, 0, (float)x + (float)w / 2,
        0, (float)h, 0, (float)y + (float)h / 2,
        0, 0, 1, 0,
        0, 0, 0, 1
    };
    draw_square(r, place, color);
}

void renderer_destroy(Renderer *r) {
    mesh_destroy(&r->square);
    glDeleteProgram(r->shader);
}
