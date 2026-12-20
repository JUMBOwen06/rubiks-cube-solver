#ifndef SOLVER_H
#define SOLVER_H

#include "cube.h"
#include "scramble.h"

#define SOLVE_MAX 800   /* room for the longest solution the solver can build */

/* fills out with moves that solve the cube; returns how many, or -1 if the
 * cube cannot be solved (e.g. a twisted corner) */
int cube_solve(const Cube *cube, Move out[SOLVE_MAX]);

#endif
