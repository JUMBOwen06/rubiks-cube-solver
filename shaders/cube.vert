#version 330 core

layout (location = 0) in vec3 position;

// runs once per point: decides where it lands on screen (-1 to 1 each way)
void main() {
    gl_Position = vec4(position, 1.0);
}
