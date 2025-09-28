#include "DrawableObject.h"
#include "Model.h"
#include "ShaderProgram.h"
#include "Transformation.h"

DrawableObject::DrawableObject(std::unique_ptr<Model> m, std::shared_ptr<ShaderProgram> s)
    : model(std::move(m)), shaderProgram(std::move(s)) {
    transformation = std::make_unique<Transformation>();
}

void DrawableObject::draw(const glm::mat4& viewProj) const {
    shaderProgram->use();

    // Pùvodní shader v tomto projektu nepoužívá matice, ale pro budoucí rozšíøení by se použilo:
    /*
    glm::mat4 MVP = viewProj * transformation->getMatrix();
    shaderProgram->setMat4("MVP", MVP);
    */
    shaderProgram->setVec4("u_Color", color);

    model->draw();
}

Transformation& DrawableObject::getTransformation() {
    return *transformation;
}