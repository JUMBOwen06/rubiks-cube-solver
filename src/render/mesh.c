#include <glad/gl.h>
#include "render/mesh.h"

void mesh_create(Mesh *m, const float *points, int count) {
    m->count = count;

    /* the VAO remembers how to read the points, the VBO holds them on the GPU */
    glGenVertexArrays(1, &m->vao);
    glBindVertexArray(m->vao);

    glGenBuffers(1, &m->vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m->vbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(count * 3 * sizeof(float)), points, GL_STATIC_DRAW);

    /* input 0 in the vertex shader: 3 floats per point */
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
}

void mesh_draw(const Mesh *m) {
    glBindVertexArray(m->vao);
    glDrawArrays(GL_TRIANGLES, 0, m->count);
}

void mesh_destroy(Mesh *m) {
    glDeleteBuffers(1, &m->vbo);
    glDeleteVertexArrays(1, &m->vao);
}
