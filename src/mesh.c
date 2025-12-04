#include "mesh.h"
#include <glad/glad.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdio.h>

void setup_mesh(Mesh *mesh, GLboolean has_indice_vector)
{
    glGenVertexArrays(1, &mesh->VAO);
    glGenBuffers(1, &mesh->VBO);

    glBindVertexArray(mesh->VAO);

    glBindBuffer(GL_ARRAY_BUFFER, mesh->VBO);
    glBufferData(GL_ARRAY_BUFFER, mesh->numVertices * mesh->stride * sizeof(float), mesh->vertices, GL_STATIC_DRAW);

    if (has_indice_vector)
    {
        glGenBuffers(1, &mesh->EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh->numIndices * sizeof(unsigned int),
                     mesh->indices, GL_STATIC_DRAW);
    }

    int stride_in_bytes = mesh->stride * sizeof(float);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
                          stride_in_bytes,
                          (void *)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
                          stride_in_bytes,
                          (void *)(3 * sizeof(float)));

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE,
                          stride_in_bytes,
                          (void *)(6 * sizeof(float)));

    glBindVertexArray(0);

    free(mesh->vertices);
    if (has_indice_vector)
    {
        free(mesh->indices);
    }
}

Mesh *create_sphere_mesh(int sectors, int stacks)
{
    float radius = 1;
    Mesh *mesh = (Mesh *)malloc(sizeof(Mesh));
    mesh->stride = 8;
    if (!mesh)
    {
        printf("Failed to allocate memory for mesh.");
        return 0;
    }
    mesh->numVertices = (stacks + 1) * (sectors + 1);

    int vertexDatasize = 8 * mesh->numVertices;
    mesh->vertices = (float *)malloc(vertexDatasize * sizeof(float));
    if (!mesh->vertices)
    {
        printf("Failed to allocate memory for vertices.");
        return 0;
    }

    mesh->numIndices = stacks * sectors * 6;
    mesh->indices = (unsigned int *)malloc(mesh->numIndices * sizeof(unsigned int));
    if (!mesh->indices)
    {
        printf("Failed to allocate memory for indices\n");
        free(mesh->vertices);
        return 0;
    }
    float stackStep = M_PI / stacks;
    float sectorStep = 2.0f * M_PI / sectors;
    int vertexIndex = 0;
    for (int i = 0; i <= stacks; ++i)
    {
        float phi = M_PI / 2.0f - i * stackStep;
        float xy = radius * cosf(phi);

        for (int j = 0; j <= sectors; ++j)
        {
            float theta = j * sectorStep;

            float x = xy * cosf(theta);
            float y = radius * sinf(phi);
            float z = xy * sinf(theta);
            mesh->vertices[vertexIndex++] = x;
            mesh->vertices[vertexIndex++] = y;
            mesh->vertices[vertexIndex++] = z;

            float nx = x / radius;
            float ny = y / radius;
            float nz = z / radius;
            mesh->vertices[vertexIndex++] = nx;
            mesh->vertices[vertexIndex++] = ny;
            mesh->vertices[vertexIndex++] = nz;

            float u = (float)j / sectors;
            float v = (float)i / stacks;
            mesh->vertices[vertexIndex++] = u;
            mesh->vertices[vertexIndex++] = v;
        }
    }

    int index = 0;
    for (int i = 0; i < stacks; ++i)
    {
        for (int j = 0; j < sectors; ++j)
        {
            int first = (i * (sectors + 1)) + j;
            int second = first + (sectors + 1);

            mesh->indices[index++] = first;
            mesh->indices[index++] = second;
            mesh->indices[index++] = first + 1;

            mesh->indices[index++] = second;
            mesh->indices[index++] = second + 1;
            mesh->indices[index++] = first + 1;
        }
    }
    GLboolean indices = 1;
    setup_mesh(mesh, indices);
    return mesh;
}
Mesh *create_cube_mesh()
{
    Mesh *mesh = (Mesh *)malloc(sizeof(Mesh));
    mesh->stride = 8;
    mesh->numVertices = 36;

    float cubeVertices[] = {
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
        0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
        0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
        -0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,

        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
        0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,

        -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        -0.5f, 0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        -0.5f, -0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,

        0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,

        -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
        0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f,
        0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,

        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
        0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
        0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f};

    size_t dataSize = sizeof(cubeVertices);

    mesh->vertices = (float *)malloc(dataSize);

    if (mesh->vertices == NULL)
        return 0;

    memcpy(mesh->vertices, cubeVertices, dataSize);
    GLboolean indices = 0;
    setup_mesh(mesh, indices);
    return mesh;
}

void destroy_mesh(Mesh *mesh)
{
    free(mesh);
}