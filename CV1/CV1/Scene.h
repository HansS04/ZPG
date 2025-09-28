#pragma once
#include <memory>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <string>
#include "DrawableObject.h" 

#include "ModelSettings.h"

class DrawableObject;
class ShaderProgram;

class Scene {
private:
    std::vector<std::unique_ptr<DrawableObject>> objects;
    std::shared_ptr<ShaderProgram> colorShaderProgram;

    // Matice kamery
    glm::mat4 projection;
    glm::mat4 view;

public:
    Scene();
    void createShaders(const std::string& vsSource, const std::string& fsSource);
    void createModels(const std::vector<ModelSettings>& all_model_settings);
    void render() const;
    void update(float deltaTime);
    DrawableObject* getFirstObject() {
        if (!objects.empty()) {
            return objects[0].get();
        }
        return nullptr;
    }
};