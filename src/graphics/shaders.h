#pragma once
#include <glad/glad.h>

// Create a shader of the given time
unsigned int create_shader(GLenum type, char* file_name);
// Create a complete shader program
// Return -1 if failed
unsigned int create_shader_program(char* frag_file, char* vert_file);

// STANDARD SHADERS
typedef enum {
    FLAT_QUAD_SHADER,
    FLAT_QUAD_PROJ_MAT,
    FLAT_QUAD_MODEL_MAT,
    FLAT_QUAD_COLOUR,
NUM_HANDLES } StandardShaders;

// Initialise standard shaders
int standard_shaders_init(void);
// Destroy standard shaders
void standard_shaders_destroy(void);

// Retrieve a handle from standard shaders
int standard_shaders_get(StandardShaders val);