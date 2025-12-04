#ifndef __MESH_H__
#define __MESH_H__

typedef struct
{
    unsigned int *indices;
    float *vertices;
    int numIndices;
    int numVertices;
    int stride;
    unsigned int VAO, VBO, EBO;
} Mesh;

Mesh *create_sphere_mesh(int sectors, int stacks);
Mesh *create_cube_mesh();
void destroy_mesh(Mesh *mesh);
#endif