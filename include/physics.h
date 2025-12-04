#ifndef __PHYSICS_H__
#define __PHYSICS_H__
#include <cglm/cglm.h>

#define SIZE_CELL 4.0f // Deve ser >= ao diâmetro da maior bola
#define SIZE_HASH 4096
#define RESTITUITION 1.0f

typedef struct
{
    vec3 *positions_ptr;
    vec3 *velocities_ptr;
    float *masses_ptr;
    float *radius_ptr;
    int number_of_objects;
    float world_size;
} Game_world;

Game_world create_game_world(int size_objects, int size_world);
void update_world_state(Game_world *world);
void destroy_world(Game_world *world);
void update_physics(Game_world *world, float delta_time);
#endif