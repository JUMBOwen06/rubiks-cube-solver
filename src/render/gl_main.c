#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "render/camera.h"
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

    /* a square is two triangles */
    const float square[] = {
        -0.5f, -0.5f, 0.0f,    0.5f, -0.5f, 0.0f,    0.5f,  0.5f, 0.0f,
        -0.5f, -0.5f, 0.0f,    0.5f,  0.5f, 0.0f,   -0.5f,  0.5f, 0.0f
    };
    Mesh mesh;
    mesh_create(&mesh, square, 6);

    Camera camera = { .yaw = 0.6f, .pitch = 0.5f, .distance = 3.0f };
    int camera_slot = glGetUniformLocation(shader, "camera");
    glEnable(GL_DEPTH_TEST);    /* near things cover far ones */

    while (!window_should_close(&win)) {
        if (glfwGetKey(win.handle, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(win.handle, 1);

        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        int width, height;
        glfwGetFramebufferSize(win.handle, &width, &height);
        float matrix[16];
        camera_matrix(&camera, height > 0 ? (float)width / height : 1.0f, matrix);

        glUseProgram(shader);
        glUniformMatrix4fv(camera_slot, 1, GL_TRUE, matrix);    /* GL_TRUE: row by row */
            mesh_draw(&mesh);

        window_end_frame(&win);
    }

    mesh_destroy(&mesh);
    glDeleteProgram(shader);
    window_destroy(&win);
    return 0;
}