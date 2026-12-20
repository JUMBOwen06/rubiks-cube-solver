#version 330 core

layout (location = 0) in vec3 position;

uniform mat4 camera;    // set from gl_main.c every frame

// runs once per point: decides where it lands on screen
void main() {
    gl_Position = camera * vec4(position, 1.0);
}
