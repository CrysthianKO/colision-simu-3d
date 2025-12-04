#include <glad/glad.h>
#include <stdlib.h>
#include <stdio.h>
#include "shader.h"
#include "utils.h"

GLuint create_shader(const char *vertexFile, const char *fragmentFile)
{
    GLint success = 0;
    GLint logSize = 0;

    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    const char *vertexShaderSource = readFile(vertexFile);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (success == GL_FALSE)
    {
        glGetShaderiv(vertexShader, GL_INFO_LOG_LENGTH, &logSize);
        GLchar infoLog[logSize];
        glGetShaderInfoLog(vertexShader, logSize, &logSize, infoLog);
        glDeleteShader(vertexShader);
        printf("Vertex Shader: %s\n", infoLog);
    }

    unsigned int fragmentShader;
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    const char *fragmentShaderSource = readFile(fragmentFile);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (success == GL_FALSE)
    {
        glGetShaderiv(fragmentShader, GL_INFO_LOG_LENGTH, &logSize);
        GLchar infoLog[logSize];
        glGetShaderInfoLog(fragmentShader, logSize, &logSize, infoLog);
        glDeleteShader(fragmentShader);
        printf("Fragment Shader: %s\n", infoLog);
    }

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return shaderProgram;
}

void detach_shader()
{
    glUseProgram(0);
}

void shader_set_int(unsigned int shaderId, char *name, int value)
{
    glUniform1i(glGetUniformLocation(shaderId, name), value);
}

void shader_set_float(int shaderProgramID, const char *name, float value)
{
    glUniform1f(glGetUniformLocation(shaderProgramID, name), value);
}

void destroy_shader(unsigned int shaderID)
{
    glDeleteProgram(shaderID);
}