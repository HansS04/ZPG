#pragma once
#include <GL/glew.h>
#include <string>
#include <memory>
#include <glm/glm.hpp>

class Shader;

class ShaderProgram {
private:
    GLuint ID;
    std::unique_ptr<Shader> vs, fs;

private:
    void checkLinkErrors();
    GLint getUniformLocation(const std::string& name) const;

public:
    ShaderProgram(const std::string& vsSource, const std::string& fsSource);
    ~ShaderProgram();

    void use() const;

    void setMat4(const std::string& name, const glm::mat4& mat) const;
    void setVec4(const std::string& name, const glm::vec4& vec) const;
};