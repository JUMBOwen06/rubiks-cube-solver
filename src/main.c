#include <stdio.h>
#include <string.h>
#include <time.h>
#include "cube.h"
#include "scramble.h"
#include "solver.h"

#define SCRAMBLE_LEN 20
#define LINE_LEN 256    /* shortcut: longer input is split across turns, raise if needed */

/* apply every move on the line, or none if one is invalid. 1 if applied, else 0 */
static int apply_line(Cube *cube, char *line) {
    Move moves[LINE_LEN];
    int n = 0;
    for (char *tok = strtok(line, " \t\r\n"); tok; tok = strtok(NULL, " \t\r\n"))
        if (!move_parse(tok, &moves[n++])) {
            printf("Unknown move: %s (use U D F B L R, with ' or 2, e.g. R U' F2)\n", tok);
            return 0;
        }
    cube_apply_moves(cube, moves, n);
    return n > 0;
}

static void print_moves(const char *label, const Move *moves, int n) {
    printf("\n%s:", label);
    for (int i = 0; i < n; i++) printf(" %s", move_name(moves[i]));
    printf("\n");
}

int main(void) {
    Cube cube;
    /* Initial Solved Cube */
    cube_init(&cube);
    printf("Cube\n");
    cube_print(&cube);
    printf("\nSolved: %s\n", cube_is_solved(&cube) ? "yes" : "no");


    Move scramble[SCRAMBLE_LEN];
    scramble_generate(scramble, SCRAMBLE_LEN, (unsigned)time(NULL));
    cube_apply_moves(&cube, scramble, SCRAMBLE_LEN);

    print_moves("Scramble", scramble, SCRAMBLE_LEN);
    cube_print(&cube);
    printf("\nSolved: %s\n", cube_is_solved(&cube) ? "yes" : "no");

    char line[LINE_LEN];
    while (printf("\nMove (solve to solve, q to quit): "), fflush(stdout), fgets(line, sizeof line, stdin)) {
        if (line[0] == 'q') break;
        if (strncmp(line, "solve", 5) == 0) {
            Move solution[SOLVE_MAX];
            int n = cube_solve(&cube, solution);
            if (n < 0) {
                printf("This cube cannot be solved\n");
                continue;
            }
            print_moves("Solution", solution, n);
            printf("(%d moves)\n", n);
            cube_apply_moves(&cube, solution, n);
        } else if (!apply_line(&cube, line)) continue;
        cube_print(&cube);
        printf("\nSolved: %s\n", cube_is_solved(&cube) ? "yes" : "no");
    }

    return 0;
}

/*

     U move 
    printf("After U\n");
    cube_move_U(&cube);
    cube_print(&cube);
    printf("\nSolved: %s\n", cube_is_solved(&cube) ? "yes" : "no");

    U' move 
    printf("After U'\n");
    cube_move_U_prime(&cube);
    cube_print(&cube);
    printf("\nSolved: %s\n", cube_is_solved(&cube) ? "yes" : "no");



    D move 
    printf("After D\n");
    cube_move_D(&cube);
    cube_print(&cube);
    printf("\nSolved: %s\n", cube_is_solved(&cube) ? "yes" : "no");

    D' move
    printf("After D'\n");
    cube_move_D_prime(&cube);
    cube_print(&cube);
    printf("\nSolved: %s\n", cube_is_solved(&cube) ? "yes" : "no");
    


    F move
    printf("After F\n");
    cube_move_F(&cube);
    cube_print(&cube);
    printf("\nSolved: %s\n", cube_is_solved(&cube) ? "yes" : "no");



    R move
    printf("After R\n");
    cube_move_R(&cube);
    cube_print(&cube);
    printf("\nSolved: %s\n", cube_is_solved(&cube) ? "yes" : "no");

    R' move
    printf("After R'\n");
    cube_move_R_prime(&cube);
    cube_print(&cube);
    printf("\nSolved: %s\n", cube_is_solved(&cube) ? "yes" : "no");



    L move
    printf("After l\n");
    cube_move_L(&cube);
    cube_print(&cube);
    printf("\nSolved: %s\n", cube_is_solved(&cube) ? "yes" : "no");

    L' move
    printf("After l'\n");
    cube_move_L_prime(&cube);
    cube_print(&cube);
    printf("\nSolved: %s\n", cube_is_solved(&cube) ? "yes" : "no");



    F move
    printf("After F\n");
    cube_move_F(&cube);
    cube_print(&cube);
    printf("\nSolved: %s\n", cube_is_solved(&cube) ? "yes" : "no");

    F' move
    printf("After l'\n");
    cube_move_F_prime(&cube)F
    cube_print(&cube);
    printf("\nSolved: %s\n", cube_is_solved(&cube) ? "yes" : "no");
*/