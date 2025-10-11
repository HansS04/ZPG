#include "ShaderProgram.h"
#include "Shader.h"
#include "Camera.h"
#include <iostream>
#include <glm/gtc/type_ptr.hpp>
#include <stdexcept>

ShaderProgram::ShaderProgram(Shader& vs, Shader& fs) {
    ID = glCreateProgram();

    vs.linkShader(ID);
    fs.linkShader(ID);

    glLinkProgram(ID);
    checkLinkErrors();

}

ShaderProgram::~ShaderProgram() {
    if (ID != 0) {
        glDeleteProgram(ID);
    }
}

void ShaderProgram::use() const {
    glUseProgram(ID);
}

void ShaderProgram::checkLinkErrors() {
    GLint success;
    glGetProgramiv(ID, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(ID, 512, NULL, infoLog);
        std::cerr << "SHADER_PROGRAM_LINKING_ERROR:\n" << infoLog << std::endl;
        throw std::runtime_error("Shader program linking failed.");
    }
}

GLint ShaderProgram::getUniformLocation(const std::string& name) const {
    GLint location = glGetUniformLocation(ID, name.c_str());
    if (location == -1) {
        std::cerr << "Varování: Uniform '" << name << "' nebyl nalezen v shaderu." << std::endl;
    }
    return location;
}

void ShaderProgram::update(Camera* cam) {
    if (cam) {
        cachedViewMatrix = cam->getViewMatrix();
        cachedProjectionMatrix = cam->getProjectionMatrix();
    }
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