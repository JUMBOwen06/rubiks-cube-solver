# Rubik's Cube Solver
A 3x3 Rubik's Cube solver written in C, with a 3D OpenGL visualization.

## Status
Early development.
- Cube state representation and all 12 face moves are implemented
    - U, D, R, L, F, B and their inverses
- Random scramble, printed in standard notation
- Type moves in the CLI (e.g. `R U' F2`) and see the cube after each line
- Solver (beginner's layer-by-layer method): type `solve` in the CLI
- OpenGL window skeleton (GLFW + glad) builds and runs
- Clean file structure: cube logic has no OpenGL dependency, so the CLI and solver never need a window

## Dependencies
- gcc and make
- GLFW (viewer only): `sudo apt install libglfw3-dev`
- glad (OpenGL loader): generated once and committed in `third_party/glad/`, so no extra install is needed to build

## Build
    make              # builds both the CLI and the viewer
    make run          # scramble a cube, then type moves or `solve`
    make test         # test the moves, scramble and solver
    make run-viewer   # run the 3D viewer
    make clean

## Project layout
    include/          cube.h, moves.h, scramble.h, solver.h, render/ headers
    src/              cube.c, moves.c, scramble.c, solver.c, main.c (CLI)
    src/render/       OpenGL viewer (window, shader, mesh, camera, renderer, animation)
    third_party/glad/ generated OpenGL loader

## Planned
- OpenGL rendering of the cube with animated moves