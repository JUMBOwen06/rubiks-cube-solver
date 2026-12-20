#version 330 core

// Red Green Blue, 0-1 values
const vec3 RED    = vec3(1.0, 0.0, 0.0);
const vec3 GREEN  = vec3(0.0, 1.0, 0.0);
const vec3 BLUE   = vec3(0.0, 0.0, 1.0);
const vec3 YELLOW = vec3(1.0, 1.0, 0.0);
const vec3 WHITE  = vec3(1.0, 1.0, 1.0);
const vec3 ORANGE = vec3(1.0, 0.5, 0.0);
const vec3 BLACK  = vec3(0.02, 0.02, 0.02);   // the plastic between stickers

const vec3 BUTTON = vec3(0.25, 0.28, 0.38);

// the faces in cube.h order (U D F B L R), then the COLOR_ list in renderer.h
const vec3 COLORS[9] = vec3[9](WHITE, YELLOW, GREEN, BLUE, ORANGE, RED, BLACK, BUTTON, WHITE);

uniform int color_index;    // which one to use (renderer.c)

out vec4 color;     // Red Green Blue Alpha. Alpha is how solid it is

// runs once per pixel inside the square: decides its colour
void main() {
    color = vec4(COLORS[color_index], 1.0);
}
