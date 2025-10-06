#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <string>
#include <memory>
#include <iostream>
#include <glm/glm.hpp>
#include <vector>
#include <functional> 
#include <array>

#include "Transformation.h"

class Scene;
class DrawableObject;

extern float rotationSpeed;
extern float rotationAngle;
extern bool direction;

class Application {
private:
    GLFWwindow* window;
    std::unique_ptr<Scene> scene;

    std::vector<std::function<void(Scene*)>> sceneInitializers;
    int currentScene = -1;

private:
    void setupScenes();
    void loadScene(int index);

    void setupScene0(Scene* scene);
    void setupScene1(Scene* scene);
    void setupScene2(Scene* scene);
    void setupScene3(Scene* scene);

private:
    static void error_callback(int error, const char* description);
    static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void size_callback(GLFWwindow* window, int width, int height);

public:
    static const std::string DEFAULT_VERTEX_SHADER;
    static const std::string DEFAULT_FRAGMENT_SHADER;

    Application(int width, int height, const std::string& title);
    ~Application();
    void run();
};