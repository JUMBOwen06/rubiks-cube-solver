#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "cube.h"
#include "render/renderer.h"
#include "render/window.h"

int main(void) {
    Window win;
    if (window_init(&win, 800, 600, "Rubik's Cube Solver") != 0)
        return 1;

    Renderer renderer;
    if (renderer_init(&renderer) != 0) {
        window_destroy(&win);
        return 1;
    }

    Cube cube;
    cube_init(&cube);
    Camera camera = { .yaw = 0.6f, .pitch = 0.5f, .distance = 8.0f };

    while (!window_should_close(&win)) {
        if (glfwGetKey(win.handle, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(win.handle, 1);

        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        int width, height;
        glfwGetFramebufferSize(win.handle, &width, &height);
        renderer_draw(&renderer, &cube, &camera, height > 0 ? (float)width / height : 1.0f);

        window_end_frame(&win);
    }

    renderer_destroy(&renderer);
    window_destroy(&win);
    return 0;
}