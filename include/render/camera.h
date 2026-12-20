#ifndef CAMERA_H
#define CAMERA_H

/* a camera that circles the origin and always looks at it; angles in radians */
typedef struct {
    float yaw;          /* how far around to the right */
    float pitch;        /* how far up */
    float distance;
} Camera;

/* turn the view by a mouse movement in pixels, so the cube follows the mouse */
void camera_drag(Camera *cam, float dx, float dy);

/* the matrix that takes a 3D point to its place on screen, stored row by row.
 * aspect is window width / height */
void camera_matrix(const Camera *cam, float aspect, float out[16]);

#endif
