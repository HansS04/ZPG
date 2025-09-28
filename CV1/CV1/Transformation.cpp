#include "Transformation.h"
#include <glm/gtc/matrix_transform.hpp> 


Transformation::Transformation() : modelMatrix(1.0f) {}

const glm::mat4& Transformation::getMatrix() const {
    return modelMatrix;
}

void Transformation::rotate(float angle, const glm::vec3& axis) {
    modelMatrix = glm::rotate(modelMatrix, angle, axis);
}

void Transformation::translate(const glm::vec3& translation)
{
    modelMatrix = glm::translate(modelMatrix, translation);

}

void Transformation::reset() {
    modelMatrix = glm::mat4(1.0f);
}