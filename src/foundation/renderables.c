#include "renderables.h"
#include "core/graphics/shaders.h"
#include <glad/glad.h>
#include <stdlib.h>
#include <stdio.h>

int standard_shaders_init(StandardShaders* registry)
{
    int success = 1;

    // Flat quad shader
    registry->flat_quad = create_shader_program("src/foundation/shaders/flat_quad.frag", "src/foundation/shaders/flat_quad.vert");
    if (registry->flat_quad == -1)
    {
        printf("Failed to create shader program for flat quad");
        success = 0;
    }
    else
        registry->flat_quad_colour_uniform = glGetUniformLocation(registry->flat_quad, "quadColour");
    
    return success;
}

static void flat_coloured_quad_draw(void* state)
{
    FlatColouredQuadRenderable* renderable = state;
    glUseProgram(renderable->shader_program);
    glUniform4f(renderable->colour_uniform, renderable->r, renderable->g, renderable->b, 1.0f);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

Renderer flat_coloured_quad_renderer(StandardShaders* shader_registry, float width, float height, float x, float y, float r, float g, float b)
{
    // Create renderer
    Renderer renderer;
    renderer.z = 0;
    renderer.next = NULL;
    renderer.destroy = free_state;
    
    // Create renderable state
    FlatColouredQuadRenderable* renderable = malloc(sizeof(FlatColouredQuadRenderable));
    renderable->r = r;
    renderable->g = g;
    renderable->b = b;

    unsigned int indices[] = {
        0, 1, 3,
        1, 2, 3
    };

    float vertices[] = {
        x, y, 0.0f,
        x + width, y, 0.0f,
        x + width, y - height, 0.0f,
        x, y - height, 0.0f
    };

    // Gen buffers
    unsigned int VAO, VBO, EBO;
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    // Dump vertex data in
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    // Dump element buffer data in
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    // Set up vertex attrs
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Set up shader
    renderable->shader_program = shader_registry->flat_quad;
    renderable->colour_uniform = shader_registry->flat_quad_colour_uniform;
    renderable->VAO = VAO;

    renderer.state = renderable;
    renderer.render = flat_coloured_quad_draw;
    return renderer;    
}