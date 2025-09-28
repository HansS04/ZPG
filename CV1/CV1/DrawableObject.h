#pragma once
#include <memory>
#include <glm/glm.hpp>

#include "Model.h"          // <-- PØIDAT: Vyžadováno pro std::unique_ptr<Model>
#include "ShaderProgram.h"  // <-- PØIDAT: Vyžadováno pro std::shared_ptr<ShaderProgram>
#include "Transformation.h" // <-- PØIDAT: Vyžadováno pro std::unique_ptr<Transformation>


class Model;
class ShaderProgram;
class Transformation;

class DrawableObject {
private:
    std::unique_ptr<Model> model;
    std::unique_ptr<Transformation> transformation;
    std::shared_ptr<ShaderProgram> shaderProgram;
    glm::vec4 color;

public:
    DrawableObject(std::unique_ptr<Model> m, std::shared_ptr<ShaderProgram> s);
    void draw(const glm::mat4& viewProj) const;
    Transformation& getTransformation();

    void setColor(const glm::vec4& c) { color = c; }
    const glm::vec4& getColor() const { return color; }
};