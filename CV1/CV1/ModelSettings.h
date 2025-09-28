// ModelSettings.h
#pragma once
#include <vector>
#include <glm/glm.hpp>
#include <memory>

// Pøeddeklarace, pokud budete chtít v budoucnu rùzné shadery
class ShaderProgram;

struct ModelSettings {
    std::vector<float> data;
    glm::vec4 color = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);

};