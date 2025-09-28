#include "Model.h"
#include <iostream>

Model::Model(const float* points, size_t size, GLint mode)
    : gleumMode(mode), count(size / sizeof(float) / 3) // Pøedpokládáme 3 složky (x, y, z) na vrchol
{
    // 1. VBO
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, size, points, GL_STATIC_DRAW);

    // 2. VAO
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    // Atribut 0: 3 floaty (vec3), bez mezery
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, NULL);

    glBindVertexArray(0); // Odvázání VAO
    glBindBuffer(GL_ARRAY_BUFFER, 0); // Odvázání VBO
}

Model::~Model() {
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
}

void Model::draw() const {
    glBindVertexArray(vao);
    glDrawArrays(gleumMode, 0, count);
    glBindVertexArray(0);
}