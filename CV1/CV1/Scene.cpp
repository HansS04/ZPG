#include "Scene.h"
#include "DrawableObject.h"
#include "ShaderProgram.h"
#include "Model.h"
#include "Transformation.h"
#include "Camera.h"
#include "CameraController.h" 
#include "Shader.h" 
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <stdexcept>

extern float rotationSpeed;
extern float rotationAngle;
extern bool direction;

Scene::Scene()
{
}

void Scene::createShaders(const std::string& vsSource, const std::string& fsSource) {
    // Krok 1: Vytvoøení instancí Vertex a Fragment Shaderu (Doèasné objekty)
    Shader vs(vsSource.c_str(), GL_VERTEX_SHADER);
    Shader fs(fsSource.c_str(), GL_FRAGMENT_SHADER);

    // Krok 2: Inicializace ShaderProgram s referencemi na hotové shadery.
    // TOTO JE OPRAVA VOLÁNÍ
    colorShaderProgram = std::make_shared<ShaderProgram>(vs, fs);


    int width = 1024, height = 768;

    // Inicializace Modelu a Controlleru
    camera = std::make_unique<Camera>(glm::vec3(0.0f, 1.0f, 3.0f));
    cameraController = std::make_unique<CameraController>(*camera);

    if (height > 0) {
        camera->setAspectRatio((float)width, (float)height);
    }

    // Registrace Observera
    camera->attach(colorShaderProgram.get());

    // Vynutí první pøepoèet matic a notifikaci
    camera->updateMatrices();
}
void Scene::addObject(const float* data, size_t size, const glm::vec4& color) {
    std::unique_ptr<Model> m = std::make_unique<Model>(data, size);
    std::unique_ptr<DrawableObject> obj = std::make_unique<DrawableObject>(std::move(m), colorShaderProgram);
    obj->setColor(color);
    objects.push_back(std::move(obj));
}

void Scene::render() const {
    if (!camera) return;

    for (const auto& obj : objects) {
        obj->draw(); // Volání draw bez matic
    }
}

void Scene::update(float deltaTime, int currentSceneIndex) {
    // Tìlo metody je prázdné.
    // Tímto je odstranìna veškerá pùvodní logika pro automatickou rotaci.
    if (objects.empty()) return;

    // Pokud byste v budoucnu chtìl pøidat animaci,
    // její logika by se pøidala sem.
}

DrawableObject* Scene::getFirstObject() {
    return objects.empty() ? nullptr : objects.front().get();
}

DrawableObject* Scene::getObject(size_t index) {
    if (index < objects.size()) {
        return objects[index].get();
    }
    return nullptr;
}