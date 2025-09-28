#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Transformation {
private:
    glm::mat4 modelMatrix;
public:
    Transformation();
    const glm::mat4& getMatrix() const;
    void rotate(float angle, const glm::vec3& axis);
    void translate(const glm::vec3& translation);

    void reset();
};