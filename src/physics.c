#include "physics.h"
#include "utils.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

float RADIUS_MAX = 1;
unsigned int MASS_MAX = 2;

void populate_world(Game_world *world)
{
    int objects = world->number_of_objects;
    int lower = -world->world_size;
    int upper = world->world_size;

    for (int i = 0; i < objects; i++)
    {
        int attemps = 0;
        bool colision = true;
        world->radius_ptr[i] = 1.0f + ((float)rand() / (float)(RAND_MAX)) * RADIUS_MAX;
        printf("Objeto %d - Raio: %f\n", i, world->radius_ptr[i]);

        // Calculates if the object is inside world,
        // and object is not in colision with another obj
        float valueX, valueY, valueZ;
        do
        {
            colision = false;
            float range = (float)(upper - lower);
            valueX = lower + ((float)rand() / (float)(RAND_MAX)) * range;
            valueY = lower + ((float)rand() / (float)(RAND_MAX)) * range;
            valueZ = lower + ((float)rand() / (float)(RAND_MAX)) * range;
            glm_vec3_copy((vec3){valueX, valueY, valueZ}, world->positions_ptr[i]);

            for (int j = 0; j < i; j++)
            {
                float distance_squared = glm_vec3_distance2(world->positions_ptr[i], world->positions_ptr[j]);
                float radius_sum = world->radius_ptr[i] + world->radius_ptr[j];
                float radius_sum_squared = radius_sum * radius_sum;
                if (distance_squared < radius_sum_squared)
                {
                    attemps++;
                    colision = true;
                    break;
                }
            }
            if (attemps > 1000)
            {
                fprintf(stderr, "[FALHA] Nao foi possivel encontrar espaco para o objeto %d apos 1000 tentativas.\n", i);
                exit(EXIT_FAILURE);
            }
        } while (colision);

        // iniciates velocity
        bool hasZero = true;
        do
        {
            valueX = lower + (rand() % (upper - lower + 1));
            valueY = lower + (rand() % (upper - lower + 1));
            valueZ = lower + (rand() % (upper - lower + 1));
            if (valueX != 0 || valueY != 0 || valueZ != 0)
            {
                hasZero = false;
                glm_vec3_copy((vec3){valueX, valueY, valueZ}, world->velocities_ptr[i]);
            }
        } while (hasZero);

        world->masses_ptr[i] = rand() % (MASS_MAX + 1)+ 1; // to not use mass = 0
    }
}

Game_world create_game_world(int number_of_objects, int size_world)
{
    Game_world world;

    if (number_of_objects < -1)
    {
        printf(" [FATAL] Tamanho nao pode ser menor que 0!");
        exit(EXIT_FAILURE);
    }
    world.number_of_objects = number_of_objects;
    world.world_size = size_world;

    world.positions_ptr = xmalloc(number_of_objects * sizeof(vec3));
    world.velocities_ptr = xmalloc(number_of_objects * sizeof(vec3));
    world.masses_ptr = xmalloc(number_of_objects * sizeof(float));
    world.radius_ptr = xmalloc(number_of_objects * sizeof(float));
    populate_world(&world);
    return world;
}

void destroy_world(Game_world *world)
{
    free(world->positions_ptr);
    free(world->velocities_ptr);
    free(world->masses_ptr);
    free(world->radius_ptr);
}

void check_box_colision(Game_world *world, int i)
{

    float upper = (float)world->world_size;
    float lower = -(float)world->world_size;
    float radius = world->radius_ptr[i];

    float bounciness = 1.0f;
    if (world->positions_ptr[i][0] + radius > upper)
    {
        world->positions_ptr[i][0] = upper - radius;
        world->velocities_ptr[i][0] *= -bounciness;
    }
    else if (world->positions_ptr[i][0] - radius < lower)
    {
        world->positions_ptr[i][0] = lower + radius;
        world->velocities_ptr[i][0] *= -bounciness;
    }

    if (world->positions_ptr[i][1] + radius > upper)
    {
        world->positions_ptr[i][1] = upper - radius;
        world->velocities_ptr[i][1] *= -bounciness;
    }
    else if (world->positions_ptr[i][1] - radius < lower)
    {
        world->positions_ptr[i][1] = lower + radius;
        world->velocities_ptr[i][1] *= -bounciness;
    }

    if (world->positions_ptr[i][2] + radius > upper)
    {
        world->positions_ptr[i][2] = upper - radius;
        world->velocities_ptr[i][2] *= -bounciness;
    }
    else if (world->positions_ptr[i][2] - radius < lower)
    {
        world->positions_ptr[i][2] = lower + radius;
        world->velocities_ptr[i][2] *= -bounciness;
    }
}

void update_world_state(Game_world *world)
{
    int objects = world->number_of_objects;

    for (int i = 0; i < objects; i++)
    {
        vec3 posA;
        float massA = world->masses_ptr[i];
        glm_vec3_copy(world->positions_ptr[i], posA);
        check_box_colision(world, i);
        for (int j = i + 1; j < objects; j++)
        {
            vec3 posB;
            float massB = world->masses_ptr[j];
            glm_vec3_copy(world->positions_ptr[j], posB);

            float distance = glm_vec3_distance(posA, posB);
            float radius_sum = world->radius_ptr[i] + world->radius_ptr[j];

            if (distance * distance <= radius_sum * radius_sum) // if true colision true
            {
                vec3 normal; //direction  
                glm_vec3_sub(posA, posB, normal);
                glm_vec3_divs(normal, distance, normal); // normalized vector

                vec3 relative_v;
                glm_vec3_sub(world->velocities_ptr[i], world->velocities_ptr[j], relative_v); // vel1 - vel2

                float dot_product = glm_vec3_dot(relative_v, normal);
                if (dot_product > 0.0f) // balls are moving away
                {
                    continue;
                }

                float total_mass = massA + massB;
                float inv_massA = 1.0f / massA;
                float inv_massB = 1.0f / massB;
                float impulse_j = -(1.0f + RESTITUITION) * dot_product; // magnitude
                impulse_j /= (inv_massA + inv_massB);

                vec3 impulse;
                glm_vec3_scale(normal, impulse_j, impulse); // impulse vector
                glm_vec3_muladds(impulse, inv_massA, world->velocities_ptr[i]);
                glm_vec3_muladds(impulse, -inv_massB, world->velocities_ptr[j]);

                const float percent = 0.8f;
                const float slop = 0.01f;

                float penetration_depth = radius_sum - distance;
                if (penetration_depth > slop)
                {
                    vec3 correction;
                    float magnitude = (penetration_depth / (inv_massA + inv_massB)) * percent;
                    glm_vec3_scale(normal, magnitude, correction);
                    glm_vec3_muladds(correction, inv_massA, world->positions_ptr[i]);
                    glm_vec3_muladds(correction, -inv_massB, world->positions_ptr[j]);
                }
            }
        }
    }
}

void update_physics(Game_world *world, float delta_time)
{
    int objects = world->number_of_objects;

    for (int i = 0; i < objects; i++) // add radius put this in the update world state
    {
        glm_vec3_muladds(world->velocities_ptr[i], delta_time, world->positions_ptr[i]);
    }
}