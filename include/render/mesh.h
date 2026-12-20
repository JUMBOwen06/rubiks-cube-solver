#ifndef MESH_H
#define MESH_H

typedef struct {
    unsigned int vao, vbo;
    int count;      /* number of points */
} Mesh;

/* points is x, y, z for each point; every 3 points make a triangle */
void mesh_create(Mesh *m, const float *points, int count);
void mesh_draw(const Mesh *m);
void mesh_destroy(Mesh *m);

#endif
