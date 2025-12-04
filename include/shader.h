#ifndef __SHADER_H__
#define __SHADER_H__

GLuint create_shader(const char *vertexFile, const char *fragmentFile);

void detach_shader();

void destroy_shader(unsigned int shaderID);
void shader_set_int(unsigned int shaderId, char *name, int value);
void shader_set_float(int shaderProgramID, const char *name, float value);

#endif