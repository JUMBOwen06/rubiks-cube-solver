#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "render/mesh.h"
#include "render/shader.h"
#include "render/window.h"

int main(void) {
    Window win;
    if (window_init(&win, 800, 600, "Rubik's Cube Solver") != 0)
        return 1;

    unsigned int shader = shader_load("shaders/cube.vert", "shaders/cube.frag");
    if (!shader) {
        window_destroy(&win);
        return 1;
    }

    const float triangle[] = {
        -0.5f, -0.5f, 0.0f,     /* bottom left */
         0.5f, -0.5f, 0.0f,     /* bottom right */
         0.0f,  0.5f, 0.0f      /* top */
    };
    Mesh mesh;
    mesh_create(&mesh, triangle, 3);

    while (!window_should_close(&win)) {
        if (glfwGetKey(win.handle, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(win.handle, 1);

        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader);
        mesh_draw(&mesh);

        window_end_frame(&win);
    }

    mesh_destroy(&mesh);
    glDeleteProgram(shader);
    window_destroy(&win);
    return 0;
}