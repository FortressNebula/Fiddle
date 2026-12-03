#include "rendering.h"

void bake_orthographic_camera(OrthographicCamera *camera)
{
    glm_ortho(camera->x, camera->x + camera->width, camera->y - camera->height, camera->y, camera->near_clipping, camera->far_clipping, camera->baked);
}