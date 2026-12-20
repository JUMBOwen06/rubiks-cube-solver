#include <stdio.h>
#include <string.h>
#include "cube.h"
#include "moves.h"
#include "scramble.h"
#include "solver.h"
#include "render/animation.h"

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

static int check(const char *name, int ok) {
    printf("%s %s\n", ok ? "ok  " : "FAIL", name);
    return !ok;
}

static void init_unique(Cube *cube) {
    for (int f = 0; f < NUM_FACES; f++)
        for (int i = 0; i < 9; i++)
            cube->stickers[f][i] = (uint8_t)(f * 9 + i);
}

static int same(const Cube *a, const Cube *b) {
    return memcmp(a, b, sizeof *a) == 0;
}

static int test_scramble(void) {
    enum { LEN = 20, SEEDS = 1000 };
    int names = 1, applies = 1, inverses = 1, valid = 1, undone = 1, repeats = 1, parses = 1;
    Move parsed;
    Cube start;
    init_unique(&start);

    /* MOVES lists X, X' per face; Move lists X, X', X2 in the same face order */
    for (int k = 0; k < NUM_MOVES; k++) {
        int face = k / 3, kind = k % 3;
        char name[3] = {"UDFBLR"[face], "\0'2"[kind], 0};
        Cube got = start, want = start;

        names &= strcmp(move_name((Move)k), name) == 0;

        parses &= move_parse(name, &parsed) && parsed == (Move)k;

        cube_apply_move(&got, (Move)k);
        MOVES[face * 2 + kind % 2].fn(&want);
        if (kind == 2) MOVES[face * 2].fn(&want);
        applies &= same(&got, &want);

        cube_apply_move(&got, move_inverse((Move)k));
        inverses &= same(&got, &start);
    }

    const char *bad[] = {"", "X", "r", "R3", "R''", "RU"};
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; i++)
        parses &= !move_parse(bad[i], &parsed);

    for (unsigned seed = 0; seed < SEEDS; seed++) {
        Move s[LEN], again[LEN];
        Cube cube = start;
        scramble_generate(s, LEN, seed);
        scramble_generate(again, LEN, seed);
        repeats &= memcmp(s, again, sizeof s) == 0;

        for (int i = 0; i < LEN; i++) {
            int f = s[i] / 3;
            valid &= (int)s[i] >= 0 && s[i] < NUM_MOVES;
            if (i > 0) valid &= f != (int)(s[i - 1] / 3);
            if (i > 1) valid &= !(f == (int)(s[i - 2] / 3) && f / 2 == (int)(s[i - 1] / 6));
        }

        cube_apply_moves(&cube, s, LEN);
        undone &= !same(&cube, &start);
        for (int i = LEN - 1; i >= 0; i--) cube_apply_move(&cube, move_inverse(s[i]));
        undone &= same(&cube, &start);
    }

    return check("move names", names)
         | check("move_parse", parses)
         | check("cube_apply_move", applies)
         | check("move_inverse", inverses)
         | check("scramble has no wasted moves", valid)
         | check("scramble undone by its inverse", undone)
         | check("same seed gives same scramble", repeats);
}

static int test_solver(void) {
    enum { LEN = 25, SEEDS = 1000 };
    int solved = 1, longest = 0, total = 0;
    Cube cube;
    Move moves[SOLVE_MAX];

    cube_init(&cube);
    int none = cube_solve(&cube, moves) == 0;

    for (unsigned seed = 0; seed < SEEDS; seed++) {
        Move s[LEN];
        cube_init(&cube);
        scramble_generate(s, LEN, seed);
        cube_apply_moves(&cube, s, LEN);

        int n = cube_solve(&cube, moves);
        if (n < 0) {
            solved = 0;
            continue;
        }
        cube_apply_moves(&cube, moves, n);
        solved &= cube_is_solved(&cube);
        total += n;
        if (n > longest) longest = n;
    }
    printf("     solutions: %d moves on average, longest %d\n", total / SEEDS, longest);

    /* impossible cubes: one edge flipped, one corner twisted */
    cube_init(&cube);
    cube.stickers[FACE_D][1] = FACE_F;
    cube.stickers[FACE_F][7] = FACE_D;
    int rejects = cube_solve(&cube, moves) == -1;
    cube_init(&cube);
    cube.stickers[FACE_D][2] = FACE_F;
    cube.stickers[FACE_F][8] = FACE_R;
    cube.stickers[FACE_R][6] = FACE_D;
    rejects &= cube_solve(&cube, moves) == -1;

    return check("solved cube needs no moves", none)
         | check("solves 1000 scrambles", solved)
         | check("rejects impossible cubes", rejects);
}

static int test_animation(void) {
    Cube cube, before;
    Move s[SCRAMBLE_LEN];
    Animation anim = {0};
    Face face;

    cube_init(&cube);
    animation_solve(&anim, &cube);
    int idle = !animation_playing(&anim) && animation_angle(&anim, &face) == 0;

    scramble_generate(s, SCRAMBLE_LEN, 1);
    cube_apply_moves(&cube, s, SCRAMBLE_LEN);
    before = cube;
    animation_solve(&anim, &cube);

    /* the cube only changes once a whole turn has been shown */
    animation_update(&anim, &cube, 0.01);
    int waits = same(&cube, &before) && animation_angle(&anim, &face) != 0;

    for (int i = 0; i < 100000 && animation_playing(&anim); i++)
        animation_update(&anim, &cube, 0.01);

    return check("solved cube has nothing to play", idle)
         | check("animation waits for the turn", waits)
         | check("animated solve ends solved", !animation_playing(&anim) && cube_is_solved(&cube));
}

int main(void) {
    int failed = test_scramble() | test_solver() | test_animation();
    for (size_t m = 0; m < sizeof MOVES / sizeof MOVES[0]; m++) {
        Cube cube;
        init_unique(&cube);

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
