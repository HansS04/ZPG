#include "Scene.h"
#include "DrawableObject.h"
#include "ShaderProgram.h"
#include "Model.h"
#include "Transformation.h"
#include <iostream>

// Externí promìnné pro rotaci (stejné jako v pùvodním kódu)
extern float rotationAngle;
extern bool direction;

Scene::Scene()
    : projection(glm::perspective(45.0f, 4.0f / 3.0f, 0.01f, 100.0f)),
    view(glm::lookAt(glm::vec3(10, 10, 10), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0)))
{
}

void Scene::createShaders(const std::string& vsSource, const std::string& fsSource) {
    colorShaderProgram = std::make_shared<ShaderProgram>(vsSource, fsSource);
}

// Scene.cpp

void Scene::createModels(const std::vector<ModelSettings>& all_model_settings) {

    // Žádné lokální promìnné pro posun (jako "float offset")!

    for (const auto& settings : all_model_settings) {
        if (settings.data.empty()) continue;

        auto model = std::make_unique<Model>(settings.data.data(), settings.data.size() * sizeof(float));
        auto object = std::make_unique<DrawableObject>(std::move(model), colorShaderProgram);



        // Nastavíme barvu dle parametru
        object->setColor(settings.color);

        objects.push_back(std::move(object));
    }
}

void Scene::render() const {
    glm::mat4 viewProjection = projection * view;
    for (const auto& obj : objects) {
        obj->draw(viewProjection);
    }
}

void Scene::update(float deltaTime) {
    // Pøíklad implementace rotace na prvním objektu (trojúhelník)
    // Pokud by byl shader upraven, rotace by se projevila
    if (!objects.empty()) {
        float angular_speed = (direction ? 1.0f : -1.0f) * rotationAngle;
        objects[0]->getTransformation().rotate(glm::radians(angular_speed * deltaTime), glm::vec3(0.0f, 0.0f, 1.0f));
    }
}