#include "Shader.h"
#include <stdexcept>
#include <iostream>

void Shader::checkCompileErrors() {
    GLint success;
    glGetShaderiv(this->id, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(this->id, 512, NULL, infoLog);

        fprintf(stderr, "SHADER_COMPILATION_ERROR:\n%s\n", infoLog);
        throw std::runtime_error("Shader compilation failed.");
    }
}

Shader::Shader(const char* shaderSrc, int shaderType)
{
    GLuint shaderID = glCreateShader(shaderType);
    glShaderSource(shaderID, 1, &shaderSrc, NULL);
    glCompileShader(shaderID);
    this->id = shaderID;

    checkCompileErrors();
}

Shader::~Shader()
{
    if (this->id != 0) {
        glDeleteShader(this->id);
        this->id = 0;
    }
}

void Shader::linkShader(GLuint program_id)
{
    if (this->id != 0 && program_id != 0) {
        glAttachShader(program_id, this->id);
    }
}