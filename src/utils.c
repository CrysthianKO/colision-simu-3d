#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

char *readFile(const char *filepath)
{
    FILE *file = fopen(filepath, "r");
    if (file == NULL)
    {
        printf("Error: Could not open file %s\n", filepath);
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *buffer = (char *)malloc(length + 1);
    if (buffer == NULL)
    {
        printf("Error: Could not allocate memory for file content.\n");
        fclose(file);
        return NULL;
    }

    fread(buffer, 1, length, file);
    buffer[length] = '\0';

    fclose(file);
    return buffer;
}

void *xmalloc(size_t size)
{
    void *ptr = malloc(size);

    if (ptr == NULL)
    {
        fprintf(stderr, "[FATAL] Falha ao alocar %zu bytes! Memória cheia.\n", size);
        exit(EXIT_FAILURE);
    }

    return ptr;
}