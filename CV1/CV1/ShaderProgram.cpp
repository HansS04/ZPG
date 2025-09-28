#include "ShaderProgram.h"
#include "Shader.h"
#include <iostream>
#include <glm/gtc/type_ptr.hpp>

ShaderProgram::ShaderProgram(const std::string& vsSource, const std::string& fsSource) {
    vs = std::make_unique<Shader>(vsSource, GL_VERTEX_SHADER);
    fs = std::make_unique<Shader>(fsSource, GL_FRAGMENT_SHADER);

    ID = glCreateProgram();
    glAttachShader(ID, vs->getID());
    glAttachShader(ID, fs->getID());
    glLinkProgram(ID);
    checkLinkErrors();
}

ShaderProgram::~ShaderProgram() {
    glDeleteProgram(ID);
}

void ShaderProgram::use() const {
    glUseProgram(ID);
}

GLint ShaderProgram::getUniformLocation(const std::string& name) const {
    return glGetUniformLocation(ID, name.c_str());
}

void ShaderProgram::setMat4(const std::string& name, const glm::mat4& mat) const {
    glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(mat));
}

void ShaderProgram::setVec4(const std::string& name, const glm::vec4& vec) const
{
    glUseProgram(ID); // Mìl by být použit pøed voláním (zde pro jistotu)
    GLint location = getUniformLocation(name);
    if (location != -1) {
        // glUniform4fv: 4 floaty (vstupní data), 1 (poèet vektorù), data
        glUniform4fv(location, 1, glm::value_ptr(vec));
    }
}

void ShaderProgram::checkLinkErrors() {
    GLint success;
    glGetProgramiv(ID, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(ID, 512, nullptr, infoLog);
        std::cerr << "SHADER_LINKING_ERROR:\n" << infoLog << std::endl;
        throw std::runtime_error("Shader program linking failed.");
    }
}