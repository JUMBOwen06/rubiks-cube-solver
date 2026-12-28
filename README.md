# Rubik's Cube Solver
A 3x3 Rubik's Cube solver written in C. It scrambles a cube, lets you turn it by typing moves, and solves it from any position. A 3D OpenGL viewer shows the solve one turn at a time.


![The cube solving itself](docs/solve.gif)


## Example
`make run` prints a random scramble and waits for input. Typing `solve` gives:

```
Scramble: F' L2 R2 D U' F R' B U' B2 D2 F' U L2 U D2 F' B' L' B'
    BBG
    GWG
    YGB
OWG OYR YOY ROY
YOB YGB RRW BBR
RWW RRO BRG OYB
    GWW
    OYG
    WOW

Solved: no

Move (solve to solve, q to quit): solve

Solution: L F L' D' B' L B R D R' D' R' B R L D L' F' R F ...
(126 moves)
    WWW
    WWW
    WWW
OOO GGG RRR BBB
OOO GGG RRR BBB
OOO GGG RRR BBB
    YYY
    YYY
    YYY

Solved: yes
```

The solution is shortened here. The cube is drawn unfolded: white (U) on top, then orange (L), green (F), red (R) and blue (B) in a row, and yellow (D) at the bottom.

## Commands
| Type | What it does |
|------|--------------|
| `R` | turn the right face clockwise (also `U` `D` `F` `B` `L`) |
| `R'` | turn it counter-clockwise |
| `R2` | turn it twice |
| `R U' F2` | several moves on one line |
| `solve` | print a solution and apply it |
| `q` | quit |

Moves must be capital letters.

## How the solver works
It uses the **layer-by-layer method (LBL)**, also called the beginner's method. It's what most people learn first:
1. White cross
2. White corners
3. Middle layer
4. Yellow cross
5. Yellow face
6. Yellow corners into place
7. Yellow edges into place

Each stage has one to three standard algorithms. The solver tries them from every side of the cube until that stage is done, using the fewest algorithms it can (an iterative deepening search), then moves on. Over 1,000 test scrambles the solutions average 124 moves, and the longest is 168.

## Build
Needs gcc and make, on Linux or WSL.

    make              # build the CLI
    make run          # build and run the CLI
    make test         # run the tests
    make viewer       # build the OpenGL viewer
    make run-viewer   # build and open the 3D viewer
    make clean        # delete everything that was built

The viewer also needs GLFW: `sudo apt install libglfw3-dev`. The OpenGL loader (glad) is already in `third_party/glad/`.

In the viewer, drag with the left mouse button to look around, click SCRAMBLE to mix the cube, and click SOLVE to watch it solve itself. Esc quits. To change the speed, edit `TURN_TIME` in `src/render/animation.c`.

## Tests
`make test` checks that:
- every move matches an independent 3D model of the cube
- scrambles have no wasted moves and are undone by their inverse
- the solver solves 1,000 scrambles and rejects impossible cubes

## Project layout
    include/          cube.h, moves.h, scramble.h, solver.h, render/ headers
    src/              cube.c, moves.c, scramble.c, solver.c, main.c (CLI)
    src/render/       OpenGL viewer
    test/             tests.c
    third_party/glad/ generated OpenGL loader
    video_animations/ Manim animations for the YouTube video

The cube and solver code doesn't depend on OpenGL, so the CLI never needs a window.

## Video animations
`video_animations/` holds the [Manim](https://www.manim.community/) scenes for the YouTube video about this project. They're separate from the solver, so you don't need them to build or run it.

Install Manim, then run the scenes from inside the folder:

    pip install manim
    cd video_animations
    python -m manim -pql scenes.py S01_BigNumber   # quick preview of one scene
    python -m manim -qh scenes.py S01_BigNumber    # one scene at 1080p, 60 FPS
    python -m manim -qh -a scenes.py               # every scene at 1080p, 60 FPS

| File | What's in it |
|------|--------------|
| `scenes.py` | 16 scenes, `S01` to `S16`, in the planned order they appear in the video |
| `common.py` | the shared colours, text, 3D cube and unfolded cube |
| `fonts/` | Poppins and IBM Plex Mono, with their licences |

The finished videos go in `video_animations/media/`, which git ignores.

## To do

**Turn the cube yourself**
- Turn faces in the viewer with the keyboard
- Turn faces in the viewer by dragging them

**Better algorithms**
- CFOP: the method most speedcubers use, about 55 to 60 moves
- Kociemba's two-phase algorithm: usually just over 20 moves

**Choosing an algorithm**
- Pick the algorithm in the viewer and the CLI
- Compare them by number of moves and time taken

**Easier to follow**
- Show the current move and how many are left in the viewer
- Change the speed and pause while it solves
- Print the solution stage by stage in the CLI
