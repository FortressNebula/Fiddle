#include <stdio.h>
#include "src/core/engine.h"
#include "src/content/renderables.h"

int main(void)
{
    // Init fiddle
    Fiddle fiddle;
    if (!fiddle_init(&fiddle, 800, 600, "Test"))
        return -1;
    
    // Create camera
    OrthographicCamera camera;
    camera.x = camera.y = 0;
    camera.width = 800;
    camera.height = 600;
    camera.near_clipping = 0.1;
    camera.far_clipping = 999;
    // Bake camera
    bake_orthographic_camera(&camera);
    fiddle_camera_set(&fiddle, camera.baked, REGULAR_CAMERA);

    // Create FObject
    FObject quad;
    make_static(&quad);
    quad.renderer = flat_coloured_quad_renderer(300.0f, 300.0f, 0.0f, 0.0f, 1.0f, 0.5f, 0.1f);

    // Attach FObject
    fiddle_add_object(&fiddle, &quad);

    // Run game
    return fiddle_run(&fiddle);
}