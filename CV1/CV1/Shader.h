#pragma once
#include <GL/glew.h>
#include <stdlib.h>
#include <stdio.h>

class Shader
{
public:
	Shader(const char* shaderSrc, int shaderType);
	~Shader();
	void linkShader(GLuint shader_id);
private:
	GLuint id;
	void checkCompileErrors();
};