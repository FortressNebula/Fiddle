#pragma once
#include "core/components.h"

// Standard shaders registry
typedef struct {
    // Flat quad shader
    unsigned int flat_quad;
    int flat_quad_colour_uniform;

} StandardShaders;

// Initialise a standard shaders registry
int standard_shaders_init(StandardShaders* registry);

// Flat coloured quad renderable state
// Stores a VAO and a colour as three floating point RGB values
// Also stores a shader program
typedef struct {
    unsigned int VAO;
    unsigned int shader_program;
    int colour_uniform;
    float r,g,b;
} FlatColouredQuadRenderable;

// Creates a renderer for a flat coloured quad
// Vertices should be given in the format XYZ, in the order
// 0 -- 1
// | ## |
// 3 -- 2
// Z-value is 0 by default
// RGB defines colour of quad
// Returns a success value
Renderer flat_coloured_quad_renderer(StandardShaders* shader_registry, float width, float height, float x, float y, float r, float g, float b);
