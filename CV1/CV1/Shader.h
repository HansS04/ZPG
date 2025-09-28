#pragma once
#include <GL/glew.h>
#include <string>
#include <stdexcept>

class Shader {
private:
    GLuint ID;

private:
    void checkCompileErrors();

public:
    Shader(const std::string& source, GLenum type);
    ~Shader();
    GLuint getID() const;
};