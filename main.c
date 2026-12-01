#include <stdio.h>
#include "src/core/engine.h"
#include "src/foundation/renderables.h"

int main(void)
{
    // Init fiddle
    Fiddle fiddle;
    if (!fiddle_init(&fiddle, 800, 600, "Test"))
        return -1;
    // Init shaders
    StandardShaders shaders;
    if (!standard_shaders_init(&shaders))
    {
        return -1;
    }

    // Create FObject
    FObject quad;
    quad.updater = empty_updater();
    quad.renderer = flat_coloured_quad_renderer(&shaders, 1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 0.5f, 0.1f);

    fiddle_add_object(&fiddle, &quad);

    return fiddle_run(&fiddle);
}