#version 330 core

// Red Green Blue, 0-1 values
const vec3 RED    = vec3(1.0, 0.0, 0.0);
const vec3 GREEN  = vec3(0.0, 1.0, 0.0);
const vec3 BLUE   = vec3(0.0, 0.0, 1.0);
const vec3 YELLOW = vec3(1.0, 1.0, 0.0);
const vec3 WHITE  = vec3(1.0, 1.0, 1.0);
const vec3 ORANGE = vec3(1.0, 0.5, 0.0);

out vec4 color;     // Red Green Blue Alpha. Alpha is how solid it is

// runs once per pixel inside the triangle: decides its colour
void main() {
    color = vec4(ORANGE, 1.0);
}
