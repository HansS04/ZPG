#include "Application.h"
#include "Scene.h"
#include "DrawableObject.h" 
#include <stdexcept>
#include <glm/glm.hpp> 
#include <vector>
#include <iostream>
#include <algorithm>

#include "sphere.h"
#include "suzi_smooth.h"
#include "plain.h"
#include "tree.h" 
#include "bushes.h"
#include "gift.h"

float rotationSpeed = 40.0f;
float rotationAngle = 0.0f;
bool direction = false;

const std::string Application::DEFAULT_VERTEX_SHADER =
"#version 330\n"
"layout(location=0) in vec3 vp;"
"layout(location=1) in vec3 vn;"
"uniform mat4 u_MVP;"
"out vec3 v_Normal;"
"void main () {"
"    gl_Position = u_MVP * vec4 (vp, 1.0);"
"    v_Normal = vn;"
"}";

const std::string Application::DEFAULT_FRAGMENT_SHADER =
"#version 330\n"
"in vec3 v_Normal;"
"out vec4 fragColor;"
"uniform vec4 u_Color;"
"void main () {"
"    vec3 color = v_Normal * 0.5 + 0.5;"
"    fragColor = vec4(color, 1.0) * u_Color;"
"}";


Application::Application(int width, int height, const std::string& title) {
    if (!glfwInit()) {
        throw std::runtime_error("Failed to initialize GLFW");
    }

    glfwSetErrorCallback(error_callback);

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(width, height, title.c_str(), NULL, NULL);
    if (!window) {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window");
    }

    glfwSetWindowUserPointer(window, this);
    glfwSetKeyCallback(window, key_callback);
    glfwSetFramebufferSizeCallback(window, size_callback);

    glfwMakeContextCurrent(window);

    if (glewInit() != GLEW_OK) {
        throw std::runtime_error("Failed to initialize GLEW");
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    setupScenes();
    // Naète první scénu (index 0)
    loadScene(0);
}

Application::~Application() {
    if (window) glfwDestroyWindow(window);
    glfwTerminate();
}

void Application::run() {
    float lastTime = 0.0f;
    while (!glfwWindowShouldClose(window)) {
        float currentTime = glfwGetTime();
        float deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        scene->update(deltaTime);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        scene->render();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}



void Application::setupScene0(Scene* scene) {
    scene->clearObjects();
    scene->createShaders(DEFAULT_VERTEX_SHADER, DEFAULT_FRAGMENT_SHADER);

    scene->addObject(plain, sizeof(plain), glm::vec4(0.2f, 0.7f, 0.2f, 1.0f));
    scene->getObject(0)->getTransformation()
        .scale(glm::vec3(20.0f, 1.0f, 20.0f))
        .translate(glm::vec3(0.0f, -1.0f, 0.0f));

    scene->addObject(sphere, sizeof(sphere), glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
    scene->getObject(1)->getTransformation()
        .scale(glm::vec3(0.5f))
        .translate(glm::vec3(0.0f, 0.0f, -5.0f));

    scene->addObject(suziSmooth, sizeof(suziSmooth), glm::vec4(0.8f, 0.8f, 0.2f, 1.0f));
    scene->getObject(2)->getTransformation()
        .scale(glm::vec3(0.5f))
        .rotate(glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f))
        .translate(glm::vec3(3.0f, 0.0f, 0.0f));

    scene->addObject(tree, sizeof(tree), glm::vec4(0.4f, 0.3f, 0.1f, 1.0f));
    scene->getObject(3)->getTransformation()
        .scale(glm::vec3(1.5f))
        .translate(glm::vec3(-5.0f, -1.0f, -2.0f));

    scene->addObject(gift, sizeof(gift), glm::vec4(1.0f, 0.2f, 0.2f, 1.0f));
    scene->getObject(4)->getTransformation()
        .scale(glm::vec3(1.0f))
        .translate(glm::vec3(-5.0f, 0.0f, 5.0f))
        .rotate(glm::radians(45.0f), glm::vec3(0.0f, 1.0f, 0.0f));
}

void Application::setupScene1(Scene* scene) {
    scene->clearObjects();
    scene->createShaders(DEFAULT_VERTEX_SHADER, DEFAULT_FRAGMENT_SHADER);

    scene->addObject(plain, sizeof(plain), glm::vec4(0.7f, 0.7f, 0.7f, 1.0f));
    scene->getObject(0)->getTransformation()
        .scale(glm::vec3(10.0f, 1.0f, 10.0f))
        .translate(glm::vec3(0.0f, -1.0f, 0.0f));

    float radius = 4.0f;
    int numSuzis = 4;
    for (int i = 0; i < numSuzis; ++i) {
        float angle = 2.0f * glm::pi<float>() * (float)i / (float)numSuzis;
        float x = radius * std::cos(angle);
        float z = radius * std::sin(angle);

        scene->addObject(suziSmooth, sizeof(suziSmooth), glm::vec4(i * 0.25f, 1.0f - i * 0.25f, 0.5f, 1.0f));
        scene->getObject(i + 1)->getTransformation()
            .scale(glm::vec3(0.7f))
            .translate(glm::vec3(x, 0.0f, z))
            .rotate(angle + glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    }

    // Centrální objekt pro animaci
    scene->addObject(sphere, sizeof(sphere), glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
    scene->getObject(5)->getTransformation().scale(glm::vec3(0.5f));
}

// Scéna 2: Barevná pyramida
void Application::setupScene2(Scene* scene) {
    scene->clearObjects();
    scene->createShaders(DEFAULT_VERTEX_SHADER, DEFAULT_FRAGMENT_SHADER);

    // Podlaha
    scene->addObject(plain, sizeof(plain), glm::vec4(0.1f, 0.1f, 0.1f, 1.0f));
    scene->getObject(0)->getTransformation()
        .scale(glm::vec3(15.0f, 1.0f, 15.0f))
        .translate(glm::vec3(0.0f, -1.0f, 0.0f));

    // Dary (Gift) v pyramidì (5 objektù)
    for (int i = 0; i < 3; ++i) {
        scene->addObject(gift, sizeof(gift), glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
        scene->getObject(i + 1)->getTransformation()
            .scale(glm::vec3(1.0f))
            .translate(glm::vec3(i * 2.0f - 2.0f, 0.0f, 0.0f));
    }

    for (int i = 0; i < 2; ++i) {
        scene->addObject(gift, sizeof(gift), glm::vec4(0.0f, 0.0f, 1.0f, 1.0f));
        scene->getObject(i + 4)->getTransformation()
            .scale(glm::vec3(1.0f))
            .translate(glm::vec3(i * 2.0f - 1.0f, 2.0f, 0.0f));
    }
}

void Application::setupScene3(Scene* scene) {
    scene->clearObjects();
    scene->createShaders(DEFAULT_VERTEX_SHADER, DEFAULT_FRAGMENT_SHADER);

    scene->addObject(plain, sizeof(plain), glm::vec4(0.1f, 0.4f, 0.1f, 1.0f));
    scene->getObject(0)->getTransformation()
        .scale(glm::vec3(30.0f, 1.0f, 30.0f))
        .translate(glm::vec3(0.0f, -1.0f, 0.0f));

    scene->addObject(tree, sizeof(tree), glm::vec4(0.5f, 0.4f, 0.2f, 1.0f));
    scene->getObject(1)->getTransformation()
        .scale(glm::vec3(2.0f))
        .translate(glm::vec3(-10.0f, -1.0f, 0.0f));

    scene->addObject(tree, sizeof(tree), glm::vec4(0.5f, 0.4f, 0.2f, 1.0f));
    scene->getObject(2)->getTransformation()
        .scale(glm::vec3(1.5f))
        .translate(glm::vec3(10.0f, -1.0f, 5.0f));

    scene->addObject(sphere, sizeof(sphere), glm::vec4(1.0f, 1.0f, 0.0f, 1.0f));
    scene->getObject(3)->getTransformation()
        .scale(glm::vec3(3.0f))
        .translate(glm::vec3(20.0f, 15.0f, -30.0f));

    scene->addObject(bushes, sizeof(bushes), glm::vec4(0.1f, 0.8f, 0.1f, 1.0f));
    scene->getObject(4)->getTransformation()
        .scale(glm::vec3(5.0f))
        .translate(glm::vec3(-5.0f, -1.0f, 10.0f));
}

void Application::setupScenes() {
    sceneInitializers.push_back([this](Scene* scene) { setupScene0(scene); });
    sceneInitializers.push_back([this](Scene* scene) { setupScene1(scene); });
    sceneInitializers.push_back([this](Scene* scene) { setupScene2(scene); });
    sceneInitializers.push_back([this](Scene* scene) { setupScene3(scene); });
}

void Application::loadScene(int index) {
    if (index >= 0 && index < sceneInitializers.size()) {
        scene = std::make_unique<Scene>();
        sceneInitializers[index](scene.get());
        currentScene = index;
        std::cout << "Nactena scena: " << currentScene + 1 << std::endl;
    }
    else {
        std::cerr << "Chyba: Scéna s indexem " << index << " neexistuje." << std::endl;
    }
}


void Application::error_callback(int error, const char* description) {
    fprintf(stderr, "GLFW Error: %s\n", description);
}

void Application::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));

    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GL_TRUE);

    if (action == GLFW_PRESS) {
        if (key >= GLFW_KEY_1 && key <= GLFW_KEY_4) {
            int newSceneIndex = key - GLFW_KEY_1;
            app->loadScene(newSceneIndex);
        }

        if (key == 262) {
            direction = false;
        }
        else if (key == 263) {
            direction = true;
        }
        if (key == 265) {
            rotationSpeed *= 2;
            if (rotationSpeed > 2000.0f) rotationSpeed = 2000.0f;
        }
        else if (key == 264) {
            rotationSpeed /= 2;
            if (rotationSpeed < 1.0f) rotationSpeed = 1.0f;
        }
    }
}

void Application::size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}