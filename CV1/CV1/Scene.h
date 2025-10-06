#pragma once
#include <memory>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <string>
#include "DrawableObject.h" 

class DrawableObject;
class ShaderProgram;

class Scene {
private:
    std::vector<std::unique_ptr<DrawableObject>> objects;
    std::shared_ptr<ShaderProgram> colorShaderProgram;

    glm::mat4 projection;
    glm::mat4 view;

public:
    Scene();
    void createShaders(const std::string& vsSource, const std::string& fsSource);

    void addObject(const float* data, size_t size, const glm::vec4& color);
    void clearObjects();

    void render() const;
    void update(float deltaTime);

    DrawableObject* getObject(size_t index);
};