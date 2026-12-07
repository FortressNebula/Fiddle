#include "math.h"

void bake_transform(Transform *t)
{
    glm_mat4_identity(t->baked);
    glm_scale(t->baked, t->scale);
    vec3 axis;
    axis[0] = axis[1] = 0;
    axis[2] = 1;
    glm_rotate(t->baked, t->rotation_radians, axis);
    glm_translate(t->baked, t->position);
}