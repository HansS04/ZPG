#include "Shader.h"
#include <iostream>

Shader::Shader(const std::string& source, GLenum type) {
    ID = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(ID, 1, &src, nullptr);
    glCompileShader(ID);
    checkCompileErrors();
}

Shader::~Shader() {
    glDeleteShader(ID);
}

GLuint Shader::getID() const {
    return ID;
}

void Shader::checkCompileErrors() {
    GLint success;
    glGetShaderiv(ID, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(ID, 512, nullptr, infoLog);
        std::cerr << "SHADER_COMPILATION_ERROR:\n" << infoLog << std::endl;
        throw std::runtime_error("Shader compilation failed.");
    }
}