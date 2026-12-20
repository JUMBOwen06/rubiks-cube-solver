#include <stdio.h>
#include "cube.h"
#include "moves.h"

/* Checks every move against an independent 3D model: each sticker is a point in
 * space, and a move rotates the points in one layer. All 54 stickers get a unique
 * id, so swaps between same-coloured stickers are caught too. */

typedef struct { int x, y, z; } Vec;

/* outward normals: x = right, y = up, z = front */
static const Vec NORMAL[NUM_FACES] = {
    [FACE_U] = {0, 1, 0}, [FACE_D] = {0, -1, 0},
    [FACE_F] = {0, 0, 1}, [FACE_B] = {0, 0, -1},
    [FACE_L] = {-1, 0, 0}, [FACE_R] = {1, 0, 0}
};

static const struct {
    const char *name;
    void (*fn)(Cube *);
    Face face;
    int dir;    /* 1 = clockwise, -1 = counter-clockwise */
} MOVES[] = {
    {"U", cube_move_U, FACE_U, 1}, {"U'", cube_move_U_prime, FACE_U, -1},
    {"D", cube_move_D, FACE_D, 1}, {"D'", cube_move_D_prime, FACE_D, -1},
    {"F", cube_move_F, FACE_F, 1}, {"F'", cube_move_F_prime, FACE_F, -1},
    {"B", cube_move_B, FACE_B, 1}, {"B'", cube_move_B_prime, FACE_B, -1},
    {"L", cube_move_L, FACE_L, 1}, {"L'", cube_move_L_prime, FACE_L, -1},
    {"R", cube_move_R, FACE_R, 1}, {"R'", cube_move_R_prime, FACE_R, -1}
};

static Vec sticker_pos(int face, int i) {
    int r = i / 3, c = i % 3;
    switch (face) {
    case FACE_U: return (Vec){c - 1, 2, r - 1};
    case FACE_D: return (Vec){c - 1, -2, 1 - r};
    case FACE_F: return (Vec){c - 1, 1 - r, 2};
    case FACE_B: return (Vec){1 - c, 1 - r, -2};
    case FACE_L: return (Vec){-2, 1 - r, c - 1};
    default:     return (Vec){2, 1 - r, 1 - c};   /* FACE_R */
    }
}

/* where a point ends up after a quarter turn of the layer facing n */
static Vec turn(Vec v, Vec n, int dir) {
    int d = n.x * v.x + n.y * v.y + n.z * v.z;
    if (d < 1) return v;    /* not in this layer */
    return (Vec){
        n.x * d - dir * (n.y * v.z - n.z * v.y),
        n.y * d - dir * (n.z * v.x - n.x * v.z),
        n.z * d - dir * (n.x * v.y - n.y * v.x)
    };
}

static uint8_t sticker_at(const Cube *cube, Vec p) {
    for (int f = 0; f < NUM_FACES; f++)
        for (int i = 0; i < 9; i++) {
            Vec q = sticker_pos(f, i);
            if (q.x == p.x && q.y == p.y && q.z == p.z)
                return cube->stickers[f][i];
        }
    return 255;    /* unreachable for a valid position */
}

int main(void) {
    int failed = 0;
    for (size_t m = 0; m < sizeof MOVES / sizeof MOVES[0]; m++) {
        Cube cube;
        for (int f = 0; f < NUM_FACES; f++)
            for (int i = 0; i < 9; i++)
                cube.stickers[f][i] = (uint8_t)(f * 9 + i);

        MOVES[m].fn(&cube);

        int wrong = 0;
        for (int f = 0; f < NUM_FACES; f++)
            for (int i = 0; i < 9; i++) {
                Vec dest = turn(sticker_pos(f, i), NORMAL[MOVES[m].face], MOVES[m].dir);
                if (sticker_at(&cube, dest) != f * 9 + i) wrong++;
            }

        if (wrong) {
            printf("FAIL %s: %d wrong stickers\n", MOVES[m].name, wrong);
            failed = 1;
        } else {
            printf("ok   %s\n", MOVES[m].name);
        }
    }
    return failed;
}
