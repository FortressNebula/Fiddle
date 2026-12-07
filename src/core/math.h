#pragma once
#include <cglm/cglm.h>

// Represents the position, rotation, and scaling of some FObject
typedef struct {
    vec3 position;
    float rotation_radians;
    vec3 scale; 
    mat4 baked;
} Transform;

void bake_transform(Transform *t);