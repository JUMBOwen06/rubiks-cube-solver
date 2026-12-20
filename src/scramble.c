#include <stdlib.h>
#include <string.h>
#include "scramble.h"
#include "moves.h"


typedef void (*MoveFn)(Cube *);

static const MoveFn QUARTER[NUM_FACES] = {
    cube_move_U,
    cube_move_D,
    cube_move_F,
    cube_move_B,
    cube_move_L,
    cube_move_R
};

static const MoveFn QUARTER_PRIME[NUM_FACES] = {
    cube_move_U_prime,
    cube_move_D_prime,
    cube_move_F_prime,
    cube_move_B_prime,
    cube_move_L_prime,
    cube_move_R_prime
};

static const char *MOVE_NAMES[NUM_MOVES] = {
    "U", "U'", "U2",
    "D", "D'", "D2",
    "F", "F'", "F2",
    "B", "B'", "B2",
    "L", "L'", "L2",
    "R", "R'", "R2"
};

/* Move is laid out as face * 3 + {quarter, prime, double}, in Face order */
void scramble_generate(Move *out, int n, unsigned seed){
    int last = -1, prev = -1;   /* faces of the previous two moves */

    srand(seed);
    for (int i = 0; i < n; i++) {
        int face;
        /* skip wasted moves: same face twice (U U'), or again after its
         * opposite (U D U). Opposite faces are paired, so face / 2 is the axis */
        do {
            face = rand() % NUM_FACES;
        } while (face == last || (face == prev && face / 2 == last / 2));

        out[i] = (Move)(face * 3 + rand() % 3);
        prev = last;
        last = face;
    }
}

void cube_apply_move(Cube *cube, Move m){
    int face = m / 3;
    switch (m % 3) {
    case 0: QUARTER[face](cube); break;
    case 1: QUARTER_PRIME[face](cube); break;
    case 2: QUARTER[face](cube); QUARTER[face](cube); break;
    }
}

void cube_apply_moves(Cube *cube, const Move *moves, int n){
    for (int i = 0; i < n; i++) cube_apply_move(cube, moves[i]);
}

Move move_inverse(Move m){
    switch (m % 3) {
    case 0: return (Move)(m + 1);
    case 1: return (Move)(m - 1);
    default: return m;   /* a double undoes itself */
    }
}

int move_parse(const char *name, Move *out){
    for (int m = 0; m < NUM_MOVES; m++)
        if (strcmp(name, MOVE_NAMES[m]) == 0) {
            *out = (Move)m;
            return 1;
        }
    return 0;
}

const char *move_name(Move m){
    return MOVE_NAMES[m];
}