#include "engine.h"
#include "graphics/rendering.h"
#include "graphics/shaders.h"
#include <stdio.h>
#include <string.h>

#pragma region boilerplate
static void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}  


static GLFWwindow* make_window(int width, int height, char* name)
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(width, height, name, NULL, NULL);
    if (window == NULL)
    {
        printf("Failed to initialise GLFW!\n");
        glfwTerminate();
        return NULL;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        printf("Failed to initialise GLAD!\n");
        glfwTerminate();
        return NULL;
    }

    glViewport(0, 0, width, height);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    return window;
}
#pragma endregion

void fiddle_update(void *state, FRenderer *renderer, FObject *chain_head)
{
    GLFWwindow* window = state;
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, 1);
    }
    return;
}


void fiddle_render(void *state, FGraphicsContext *ctx, void *special_ctx)
{
    glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}


int fiddle_init(Fiddle *fiddle, int width, int height, char* name)
{
    strcpy(fiddle->name, name);
    fiddle->width = width;
    fiddle->height = height;

    fiddle->window = make_window(width, height, name);
    if (fiddle->window == NULL)
    {
        printf("Failed to initialise Fiddle\n");
        return 0;
    }

    if (!standard_shaders_init())
    {
        printf("Failed to compile standard shaders!");
        return 0;
    }

    FObject engine;
    engine.laziness = 0;
    engine.next = NULL;
    engine.state = fiddle->window;
    engine.update = fiddle_update;
    engine.destroy = destroy_nothing;
    fiddle->engine = engine;
    fiddle->object_list = &fiddle->engine;

    FRenderer renderer;
    renderer.z = 0;
    renderer.next = NULL;
    renderer.state = NULL;
    renderer.render = fiddle_render;
    renderer.destroy = destroy_nothing;
    fiddle->engine.renderer = renderer;
    fiddle->renderer_list = &fiddle->engine.renderer;

    FGraphicsContext context;
    for (size_t i = 0; i < NUM_CAMERAS; i++)
        glm_mat4_identity(context.cameras[i]);
    fiddle->gfx_context = context;

    
    return 1;
}


void fiddle_special_gfx_context(Fiddle *fiddle, void* ctx)
{
    fiddle->special_gfx_context = ctx;
}


void fiddle_camera_set(Fiddle *fiddle, mat4 camera, FGCTXCameraID cameraID)
{
    memcpy(fiddle->gfx_context.cameras[cameraID], camera, sizeof(mat4));
}


int fiddle_add_object(Fiddle* fiddle, FObject* object)
{
    // attach object to updater and renderer chains
    // only add renderer if run or destroy methods are non-empty
    attach_fobject(fiddle->object_list, object);
    attach_renderer(fiddle->renderer_list, &object->renderer);
}


int fiddle_run(Fiddle* fiddle)
{
    // Run window
    while (!glfwWindowShouldClose(fiddle->window))
    {
        // linked list pointers
        FObject *updater_ptr = fiddle->object_list;
        FRenderer *renderer_ptr = fiddle->renderer_list;

        // update everything
        while (updater_ptr != NULL)
        {
            updater_ptr->update(updater_ptr->state, &updater_ptr->renderer, fiddle->object_list);
            updater_ptr = updater_ptr->next;
        }

        // render everything
        while (renderer_ptr != NULL)
        {
            renderer_ptr->render(renderer_ptr->state, &fiddle->gfx_context, fiddle->special_gfx_context);
            renderer_ptr = renderer_ptr->next;
        }

        glfwPollEvents();
        glfwSwapBuffers(fiddle->window);
    }

    // Destroy
    destroy_fobjects(fiddle->object_list);
    return 0;
}