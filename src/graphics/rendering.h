#pragma once
#include <cglm/cglm.h>

// Camera enum
typedef enum {
    GUI_CAMERA,
    REGULAR_CAMERA,
    SPECIAL_CAMERA1,
    SPECIAL_CAMERA2,
NUM_CAMERAS } FGCTXCameraID;

// Standard context struct that stores information for 4 cameras
typedef struct {
    mat4 cameras[NUM_CAMERAS];
} FGraphicsContext;

// All the information required for an orthographic camera
typedef struct {
    float x,y;
    float width,height;
    float near_clipping, far_clipping;
    mat4 baked;
} OrthographicCamera;

// Bake an orthographic camera's data into a projection matrix
void bake_orthographic_camera(OrthographicCamera *camera);