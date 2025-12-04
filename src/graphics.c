#include <glad/glad.h>
#include "graphics.h"
#include "shader.h"

void setup_ilumination(GLuint shader_id)
{
}

void draw_spheres(GLuint shader_id, GLuint texture, GLuint model_loc, Mesh *mesh, Game_world *world)
{
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);
    shader_set_float(shader_id, "alphaValue", 1.0f);
    glBindVertexArray(mesh->VAO);
    for (int i = 0; i < world->number_of_objects; i++)
    {
        mat4 model = GLM_MAT4_IDENTITY_INIT;
        glm_translate(model, world->positions_ptr[i]);
        glm_scale_uni(model, world->radius_ptr[i]);
        glUniformMatrix4fv(model_loc, 1, GL_FALSE, (float *)model);
        glDrawElements(GL_TRIANGLES, mesh->numIndices, GL_UNSIGNED_INT, 0);
    }
}

void draw_cube(GLuint shader_id, GLuint texture, GLuint model_loc, Mesh *mesh, Game_world *world)
{
    shader_set_float(shader_id, "alphaValue", 0.3f);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);
    glBindVertexArray(mesh->VAO);
    mat4 model = GLM_MAT4_IDENTITY_INIT;
    glm_translate(model, (vec3){0.0f, 0.0f, 0.0f});
    glm_scale_uni(
        model,
        world->world_size *
            2.0);                                               //* by 2 bc i dont want to update the cube mesh vertices:p
    glUniformMatrix4fv(model_loc, 1, GL_FALSE, (float *)model); // Send model 1
    glDrawArrays(GL_TRIANGLES, 0, 36);
}