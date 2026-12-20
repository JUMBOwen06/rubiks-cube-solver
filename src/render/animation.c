#include "render/animation.h"

#define TURN_TIME  0.4      /* seconds for a quarter turn: raise to slow the solve down */
#define PAUSE_TIME 0.1      /* seconds to rest between moves */
#define QUARTER    1.5707963f

static double turn_time(Move m) {
    return m % 3 == 2 ? 2 * TURN_TIME : TURN_TIME;  /* a double turns twice as far */
}

void animation_stop(Animation *a) {
    a->count = a->next = 0;
    a->elapsed = 0;
}

void animation_solve(Animation *a, const Cube *cube) {
    animation_stop(a);
    int n = cube_solve(cube, a->moves);
    if (n > 0) a->count = n;
}

int animation_playing(const Animation *a) {
    return a->next < a->count;
}

void animation_update(Animation *a, Cube *cube, double seconds) {
    if (!animation_playing(a)) return;
    a->elapsed += seconds;
    if (a->elapsed >= turn_time(a->moves[a->next]) + PAUSE_TIME) {
        cube_apply_move(cube, a->moves[a->next++]);
        a->elapsed = 0;
    }
}

float animation_angle(const Animation *a, Face *face) {
    *face = FACE_U;
    if (!animation_playing(a)) return 0;

    Move m = a->moves[a->next];
    *face = (Face)(m / 3);

    float t = (float)(a->elapsed / turn_time(m));
    if (t > 1) t = 1;               /* turned, now resting */
    t = t * t * (3 - 2 * t);        /* start and stop gently */

    static const float FULL[3] = {-QUARTER, QUARTER, -2 * QUARTER};  /* X, X', X2 */
    return FULL[m % 3] * t;
}
