#pragma once
#include "core/fobject.h"
#include <cglm/cglm.h>

// Flat coloured quad renderable state
// Stores a VAO and a colour as three floating point RGB values
typedef struct {
    unsigned int VAO;
    float r,g,b;
    mat4 transform;
} FlatColouredQuadRenderable;
 
// Creates a renderer for a flat coloured quad
// Vertices should be given in the format XYZ, in the order
// 0 -- 1
// | ## |
// 3 -- 2
// Z-value is 0 by default
// RGB defines colour of quad
// Returns a success value
FRenderer flat_coloured_quad_renderer(float width, float height, float x, float y, float r, float g, float b);
