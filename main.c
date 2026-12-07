#include <stdio.h>
#include <string.h>
#include "src/core/engine.h"
#include "src/content/renderables.h"
#include "spinny_quad.h"

void update(void *state, FRenderer *renderer, FObject *object_list)
{
    MyUpdateable *updateable = state;
    GLFWwindow* window = object_list->state;

    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
    {
        
        updateable->transform.rotation_radians += 0.01;
        bake_transform(&updateable->transform);

        FlatColouredQuadRenderable *renderable = renderer->state;
        memcpy(renderable->transform, updateable->transform.baked, sizeof(mat4));
    }
}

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
    quad.bitmask = 0;
    quad.laziness = 1;
    quad.next = NULL;
    
    MyUpdateable *state = malloc(sizeof(MyUpdateable));
    Transform transform;
    transform.position[0] = transform.position[1] = transform.position[2] = 0;
    transform.scale[0] = transform.scale[1] = transform.scale[2] = 1;
    transform.rotation_radians = 0;
    state->transform = transform;

    quad.state = state;
    quad.update = update;
    quad.destroy = free_state;

    quad.renderer = flat_coloured_quad_renderer(300.0f, 300.0f, 0.0f, 0.0f, 1.0f, 0.5f, 0.1f);

    // Attach FObject
    fiddle_add_object(&fiddle, &quad);

    // Run game
    return fiddle_run(&fiddle);
}