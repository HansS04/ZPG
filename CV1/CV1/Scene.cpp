#include "Scene.h"
#include "DrawableObject.h"
#include "ShaderProgram.h"
#include "Model.h"
#include "Transformation.h"
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

extern float rotationSpeed;
extern float rotationAngle;
extern bool direction;

Scene::Scene()
    : projection(glm::perspective(glm::radians(45.0f), 4.0f / 3.0f, 0.01f, 100.0f)),
    view(glm::lookAt(glm::vec3(0, 5, 10), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0)))
{
}

void Scene::createShaders(const std::string& vsSource, const std::string& fsSource) {
    colorShaderProgram = std::make_shared<ShaderProgram>(vsSource, fsSource);
}

void Scene::addObject(const float* data, size_t size, const glm::vec4& color) {
    auto model = std::make_unique<Model>(data, size);
    auto drawable = std::make_unique<DrawableObject>(std::move(model), colorShaderProgram);
    drawable->setColor(color);
    objects.push_back(std::move(drawable));
}

DrawableObject* Scene::getObject(size_t index) {
    if (index < objects.size()) {
        return objects[index].get();
    }
    return nullptr;
}

void Scene::render() const {
    for (const auto& obj : objects) {
        obj->draw(view, projection);
    }
}

void Scene::update(float deltaTime) {
    if (objects.size() < 2) return;

    DrawableObject* target = getObject(1);
    if (!target) return;

    float rotationDelta = rotationSpeed * deltaTime;
    if (direction) {
        rotationAngle += rotationDelta;
    }
    else {
        rotationAngle -= rotationDelta;
    }

    rotationAngle = std::fmod(rotationAngle, 2.0f * glm::pi<float>());

    Transformation& transform = target->getTransformation();
    transform.reset();

    transform.rotate(rotationAngle, glm::vec3(0.0f, 1.0f, 0.0f));

    transform.scale(glm::vec3(0.5f));
    transform.translate(glm::vec3(0.0f, 0.0f, -5.0f));
}

void Scene::clearObjects() {
    objects.clear();
}