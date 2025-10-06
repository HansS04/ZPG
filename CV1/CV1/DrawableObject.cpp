#include "DrawableObject.h"
#include "Model.h"
#include "ShaderProgram.h"
#include "Transformation.h"
#include <glm/gtc/matrix_transform.hpp>

DrawableObject::DrawableObject(std::unique_ptr<Model> m, std::shared_ptr<ShaderProgram> s)
    : model(std::move(m)), shaderProgram(std::move(s)) {
    transformation = std::make_unique<Transformation>();
}

void DrawableObject::draw(const glm::mat4& view, const glm::mat4& projection) const {
    shaderProgram->use();

    glm::mat4 modelMatrix = transformation->getMatrix();

    glm::mat4 MVP = projection * view * modelMatrix;

    shaderProgram->setMat4("u_MVP", MVP);
    shaderProgram->setVec4("u_Color", color);

    model->draw();
}

Transformation& DrawableObject::getTransformation() {
    return *transformation;
}