#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <string>
#include <memory>
#include <iostream>
#include <glm/glm.hpp>
#include <vector>

#include "ModelSettings.h"

class Scene;


class Application {
private:
    GLFWwindow* window;
    std::unique_ptr<Scene> scene;

private:
    static void error_callback(int error, const char* description);
    static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void size_callback(GLFWwindow* window, int width, int height);

public:
    static const std::string DEFAULT_VERTEX_SHADER;
    static const std::string DEFAULT_FRAGMENT_SHADER;

    Application(int width, int height, const std::string& title,
        std::string v_shader = DEFAULT_VERTEX_SHADER,
        std::string f_shader = DEFAULT_FRAGMENT_SHADER,
        const std::vector<ModelSettings>& all_model_settings = {}
    );
    ~Application();
    void run();
};