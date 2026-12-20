#ifndef ANIMATION_H
#define ANIMATION_H

#include "cube.h"
#include "scramble.h"
#include "solver.h"

/* a list of moves played one at a time; start it as {0} */
typedef struct {
    Move moves[SOLVE_MAX];
    int count, next;    /* how many moves, and which one is turning now */
    double elapsed;     /* seconds into the current move */
} Animation;

void  animation_solve(Animation *a, const Cube *cube);  /* play the solution */
void  animation_stop(Animation *a);
int   animation_playing(const Animation *a);
void  animation_update(Animation *a, Cube *cube, double seconds); /* turns the cube as moves finish */
float animation_angle(const Animation *a, Face *face);  /* which layer is turning, and how far (radians) */

#endif
