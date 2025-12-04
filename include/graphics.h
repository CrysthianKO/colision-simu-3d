#ifndef __GRAPHICS_H__
#define __GRAPHICS_H__
#include "mesh.h"
#include "physics.h"

void draw_spheres(GLuint shader_id, GLuint texture, GLuint model_loc,Mesh* mesh,Game_world *world);
void draw_cube(GLuint shader_id, GLuint texture, GLuint model_loc, Mesh *mesh, Game_world *world);
#endif