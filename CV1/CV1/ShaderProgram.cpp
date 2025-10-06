#include "ShaderProgram.h"
#include "Shader.h"
#include <iostream>
#include <glm/gtc/type_ptr.hpp>
#include <stdexcept>

// Assuming Shader class and linking logic is handled correctly in the constructor
ShaderProgram::ShaderProgram(const std::string& vsSource, const std::string& fsSource) {
    // ... (Shader compilation and linking logic) ...
    vs = std::make_unique<Shader>(vsSource, GL_VERTEX_SHADER);
    fs = std::make_unique<Shader>(fsSource, GL_FRAGMENT_SHADER);

    ID = glCreateProgram();
    glAttachShader(ID, vs->getID());
    glAttachShader(ID, fs->getID());
    glLinkProgram(ID);
    // Assuming checkLinkErrors exists and is called here
    checkLinkErrors(); 
}

ShaderProgram::~ShaderProgram() {
    glDeleteProgram(ID);
}

void ShaderProgram::use() const {
    glUseProgram(ID);
}

GLint ShaderProgram::getUniformLocation(const std::string& name) const {
    GLint location = glGetUniformLocation(ID, name.c_str());
    if (location == -1) {
        std::cerr << "Varování: Uniform '" << name << "' nebyl nalezen v shaderu." << std::endl;
    }
    return location;
}


void ShaderProgram::setMat4(const std::string& name, const glm::mat4& mat) const {
    glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(mat));
}

void ShaderProgram::setVec4(const std::string& name, const glm::vec4& vec) const {
    GLint location = getUniformLocation(name);
    if (location != -1) {
        glUniform4fv(location, 1, glm::value_ptr(vec));
    }
}
void ShaderProgram::checkLinkErrors() {
    GLint success;
    glGetProgramiv(ID, GL_LINK_STATUS, &success);

    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(ID, 512, nullptr, infoLog);
        std::cerr << "--- SHADER_LINKING_ERROR ---\n" << infoLog << std::endl;
        throw std::runtime_error("Shader program linking failed.");
    }
}