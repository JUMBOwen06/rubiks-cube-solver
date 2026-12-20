#include <math.h>
#include <string.h>
#include "render/camera.h"

#define FOV  0.8f       /* how wide the camera sees, in radians (about 45 degrees) */
#define NEAR 0.1f       /* anything closer than this or further than FAR is not drawn */
#define FAR  100.0f

void camera_matrix(const Camera *cam, float aspect, float out[16]) {
    float cy = cosf(cam->yaw),   sy = sinf(cam->yaw);
    float cp = cosf(cam->pitch), sp = sinf(cam->pitch);

    /* Where a point is as seen by the camera. Each row is multiplied by (x, y, z, 1).
     * Moving the camera right and up is the same as turning the world left and down. */
    float right[4]  = {cy,       0,  -sy,      0};
    float up[4]     = {-sp * sy, cp, -sp * cy, 0};
    float toward[4] = {cp * sy,  sp, cp * cy,  -cam->distance};  /* negative = in front */

    /* Perspective: the last row is the distance from the camera. OpenGL divides
     * everything by it, which is what makes far things smaller. */
    float zoom = 1.0f / tanf(FOV / 2);
    float m[4][4];
    for (int i = 0; i < 4; i++) {
        m[0][i] = right[i] * zoom / aspect;
        m[1][i] = up[i] * zoom;
        m[2][i] = toward[i] * (FAR + NEAR) / (NEAR - FAR);      /* depth, -1 near to 1 far */
        m[3][i] = -toward[i];
    }
    m[2][3] += 2 * FAR * NEAR / (NEAR - FAR);

    memcpy(out, m, sizeof m);
}
