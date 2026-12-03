#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>
#include "fobject.h"

// Instance of Fiddle
typedef struct {
    // Name of the window
    char name[256];
    // Size of the window
    int width, height;

    // The engine's own FObject. do not touch!
    FObject engine;
    // Standard graphics context
    FGraphicsContext gfx_context;
    // Special user-defined rendering context for all renderers
    void* special_gfx_context;
    
    // Head of the FObject chain linked list
    FObject *object_list;
    // Head of the renderer chain linked list
    FRenderer *renderer_list;
    // GLFW window pointer
    GLFWwindow *window;
} Fiddle;

// Initialise Fiddle with the given parameters
// @param fiddle a pointer to your instance of Fiddle
// @param width width of the window
// @param height height of the window
// @param name name of the window
// @returns 1 if the initialisation succeeded, or else 0
int fiddle_init(Fiddle *fiddle, int width, int height, char* name);

// Run fiddle
// @param fiddle a pointer to your instance of Fiddle
// @returns 0 if the program succeeded, or else -1
int fiddle_run(Fiddle *fiddle);

// Attach a FObject to the Fiddle instance
// @param fiddle a pointer to your instance of fiddle
// @param object a pointer to your FObject
// @returns 1 if the attachment succeeded, or else 0
int fiddle_add_object(Fiddle *fiddle, FObject *object);

#pragma region Camera stuff
// Assign some special rendering context to fiddle
void fiddle_special_gfx_context(Fiddle *fiddle, void* ctx);

// Assign a projection matrix to a given camera slot 
void fiddle_camera_set(Fiddle *fiddle, mat4 camera, FGCTXCameraID cameraID);
#pragma endregion