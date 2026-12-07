#include "renderables.h"
#include "graphics/shaders.h"
#include <glad/glad.h>
#include <stdlib.h>
#include <stdio.h>

static void flat_coloured_quad_draw(void *state, FGraphicsContext *ctx, void *special_ctx)
{
    FlatColouredQuadRenderable* renderable = state;
    glUseProgram(standard_shaders_get(FLAT_QUAD_SHADER));
    glUniform4f(standard_shaders_get(FLAT_QUAD_COLOUR), renderable->r, renderable->g, renderable->b, 1.0f);
    glUniformMatrix4fv(standard_shaders_get(FLAT_QUAD_MODEL_MAT), 1, GL_FALSE, (const float *)renderable->transform);
    glUniformMatrix4fv(standard_shaders_get(FLAT_QUAD_PROJ_MAT), 1, GL_FALSE, (const float *)ctx->cameras[REGULAR_CAMERA]);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

FRenderer flat_coloured_quad_renderer(float width, float height, float x, float y, float r, float g, float b)
{
    // Create renderer
    FRenderer renderer;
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
        x, y, -0.5f,
        x + width, y, -0.5f,
        x + width, y - height, -0.5f,
        x, y - height, -0.5f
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
    renderable->VAO = VAO;
    glm_mat4_identity(renderable->transform);

    renderer.state = renderable;
    renderer.render = flat_coloured_quad_draw;
    return renderer;    
}