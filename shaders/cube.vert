#version 330 core

layout (location = 0) in vec3 position;

uniform mat4 place;     // puts the square on the cube (renderer.c)
uniform mat4 camera;    // puts the 3D point on screen (camera.c)

// runs once per point: decides where it lands on screen
void main() {
    gl_Position = camera * place * vec4(position, 1.0);
}
