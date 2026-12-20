#include <stddef.h>
#include "solver.h"

/* Beginner's layer-by-layer method. Algorithms are written the usual way, for a
 * cube held with white on the bottom and yellow on top. Our cube has white on U,
 * so turn_face() translates each letter to the real face. */

#define MAX_ALGS  3
#define MAX_DEPTH 3     /* most algorithms any single goal needs */

/* side faces in order, going right around the cube with white on the bottom */
static const Face RING[4] = {FACE_F, FACE_L, FACE_B, FACE_R};

/* the first two layers in solving order, as the stickers of each piece */
typedef struct { Face face; int i; } Sticker;
static const Sticker PIECES[12][3] = {
    /* white cross (two stickers, the last one is repeated) */
    {{FACE_U, 7}, {FACE_F, 1}, {FACE_F, 1}},
    {{FACE_U, 3}, {FACE_L, 1}, {FACE_L, 1}},
    {{FACE_U, 1}, {FACE_B, 1}, {FACE_B, 1}},
    {{FACE_U, 5}, {FACE_R, 1}, {FACE_R, 1}},
    /* white corners */
    {{FACE_U, 6}, {FACE_F, 0}, {FACE_L, 2}},
    {{FACE_U, 0}, {FACE_L, 0}, {FACE_B, 2}},
    {{FACE_U, 2}, {FACE_B, 0}, {FACE_R, 2}},
    {{FACE_U, 8}, {FACE_R, 0}, {FACE_F, 2}},
    /* middle layer edges */
    {{FACE_F, 3}, {FACE_L, 5}, {FACE_L, 5}},
    {{FACE_L, 3}, {FACE_B, 5}, {FACE_B, 5}},
    {{FACE_B, 3}, {FACE_R, 5}, {FACE_R, 5}},
    {{FACE_R, 3}, {FACE_F, 5}, {FACE_F, 5}}
};

/* goals 1-12 each add one piece, 13-16 finish the yellow layer */
static const struct {
    int last_goal;
    const char *algs[MAX_ALGS];
} STAGES[] = {
    {4,  {"F2", "U' R' F R", "R U R'"}},                        /* white cross */
    {8,  {"R U R'", "F' U' F", "R U2 R' U' R U R'"}},           /* white corners */
    {12, {"U R U' R' U' F' U F", "U' L' U L U F U' F'"}},       /* middle layer */
    {13, {"F R U R' U' F'"}},                                   /* yellow cross */
    {14, {"R U R' U R U2 R'"}},                                 /* yellow face */
    {15, {"R U R' U' R' F R2 U' R' U' R U R' F'"}},             /* place corners */
    {16, {"R U' R U R U R U' R' U' R2", "R2 U R U R' U' R' U' R' U R'"}}   /* place edges */
};

/* true if this goal and every earlier one is met */
static int goal_met(const Cube *c, int goal) {
    const uint8_t *down = c->stickers[FACE_D];

    for (int p = 0; p < goal && p < 12; p++)
        for (int k = 0; k < 3; k++) {
            Sticker s = PIECES[p][k];
            if (c->stickers[s.face][s.i] != s.face) return 0;
        }
    if (goal >= 13)
        for (int i = 1; i < 9; i += 2)
            if (down[i] != FACE_D) return 0;
    if (goal >= 14)
        for (int i = 0; i < 9; i += 2)
            if (down[i] != FACE_D) return 0;
    if (goal >= 15)     /* each side's two corners match, maybe a turn away from home */
        for (int s = 0; s < 4; s++)
            if (c->stickers[RING[s]][6] != c->stickers[RING[s]][8]) return 0;
    return goal < 16 || cube_is_solved(c);
}

/* real face for an algorithm letter, with side RING[hold] facing you */
static Face turn_face(char letter, int hold) {
    switch (letter) {
    case 'U': return FACE_D;
    case 'D': return FACE_U;
    case 'F': return RING[hold];
    case 'R': return RING[(hold + 1) % 4];
    case 'B': return RING[(hold + 2) % 4];
    default:  return RING[(hold + 3) % 4];   /* L */
    }
}

static int apply_alg(Cube *cube, const char *alg, int hold, Move *out) {
    int n = 0;
    for (; *alg; alg++) {
        if (*alg == ' ' || *alg == '\'' || *alg == '2') continue;
        int kind = alg[1] == '\'' ? 1 : alg[1] == '2' ? 2 : 0;
        out[n] = (Move)(turn_face(*alg, hold) * 3 + kind);
        cube_apply_move(cube, out[n++]);
    }
    return n;
}

/* Reach the goal with exactly `depth` algorithms, trying every side to hold the
 * cube from and every yellow turn before each one. Returns moves used, or -1. */
static int search(Cube *cube, int goal, const char *const *algs, int depth, Move *out) {
    static const char *const YELLOW_TURNS[4] = {"", "U", "U'", "U2"};

    for (int t = 0; t < 4; t++) {
        Cube turned = *cube;
        int n = apply_alg(&turned, YELLOW_TURNS[t], 0, out);

        if (depth == 0) {
            if (!goal_met(&turned, goal)) continue;
            *cube = turned;
            return n;
        }
        for (int hold = 0; hold < 4; hold++)
            for (int a = 0; a < MAX_ALGS && algs[a]; a++) {
                Cube next = turned;
                int used = n + apply_alg(&next, algs[a], hold, out + n);
                int rest = search(&next, goal, algs, depth - 1, out + used);
                if (rest >= 0) {
                    *cube = next;
                    return used + rest;
                }
            }
    }
    return -1;
}

/* merge neighbouring turns of one face: R R -> R2, R R' -> nothing */
static int simplify(Move *moves, int n) {
    static const int QUARTERS[3] = {1, 3, 2};   /* X, X', X2 */
    static const int KIND[4] = {0, 0, 2, 1};    /* index 0 unused */
    int len = 0;
    for (int i = 0; i < n; i++) {
        if (len == 0 || moves[len - 1] / 3 != moves[i] / 3) {
            moves[len++] = moves[i];
            continue;
        }
        int face = moves[i] / 3;
        int q = (QUARTERS[moves[len - 1] % 3] + QUARTERS[moves[i] % 3]) % 4;
        if (q == 0) len--;
        else moves[len - 1] = (Move)(face * 3 + KIND[q]);
    }
    return len;
}

int cube_solve(const Cube *cube, Move out[SOLVE_MAX]) {
    Cube c = *cube;
    int n = 0, goal = 1;

    for (size_t s = 0; s < sizeof STAGES / sizeof STAGES[0]; s++)
        for (; goal <= STAGES[s].last_goal; goal++) {
            int used = -1;
            for (int depth = 0; depth <= MAX_DEPTH && used < 0; depth++)
                used = search(&c, goal, STAGES[s].algs, depth, out + n);
            if (used < 0) return -1;
            n += used;
        }
    return simplify(out, n);
}
