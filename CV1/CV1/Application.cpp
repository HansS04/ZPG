#include "Application.h"
#include "Scene.h"
#include <stdexcept>

// Externí promìnné z pùvodního kódu
float rotationSpeed = 40.0f;
float rotationAngle = 0.0f;
bool direction = false;


// Tímto øíkáme linkeru, že promìnná DEFAULT_... patøí do tøídy Application.
const std::string Application::DEFAULT_VERTEX_SHADER =
"#version 330\n"
"layout(location=0) in vec3 vp;"
"void main () {"
"    gl_Position = vec4 (vp, 1.0);"
"}";

const std::string Application::DEFAULT_FRAGMENT_SHADER =
"#version 330\n"
"uniform vec4 u_Color;"  // ZDE MUSÍ BÝT uniform u_Color pro dynamickou barvu!
"out vec4 fragColor;"
"void main () {"
"    fragColor = u_Color;"
"}";

Application::Application(int width, int height, const std::string& title,
    std::string v_shader, std::string f_shader,
    const std::vector<ModelSettings>& all_model_settings): window(nullptr)
{
    // Váš kód je zde logicky správnì:
    if (!glfwInit()) throw std::runtime_error("Failed to initialize GLFW");

    glfwSetErrorCallback(error_callback);

    window = glfwCreateWindow(width, height, title.c_str(), NULL, NULL);
    if (!window) {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window");
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    // Nastavení callbackù
    glfwSetWindowUserPointer(window, this);
    glfwSetKeyCallback(window, key_callback);
    glfwSetWindowSizeCallback(window, size_callback);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) throw std::runtime_error("Failed to initialize GLEW");

    int w, h;
    glfwGetFramebufferSize(window, &w, &h);
    glViewport(0, 0, w, h);

    // Tvorba scény a modelù
    scene = std::make_unique<Scene>(); // <-- OPRAVENÝ PØEKLEP!
    scene->createShaders(v_shader, f_shader);
    scene->createModels(all_model_settings);

    // *** KLÍÈOVÝ KROK: NASTAVENÍ PØEDANÉ BARVY ***
    DrawableObject* obj = scene->getFirstObject();

    

}



Application::~Application() {
    glfwDestroyWindow(window);
    glfwTerminate();
}

void Application::run() {
    double currentTime;
    double lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(window)) {
        currentTime = glfwGetTime();
        float deltaTime = (float)(currentTime - lastTime);
        lastTime = currentTime;

        // Aktualizace (zde by se mohla provádìt rotace)
        // Používáme zde rotationAngle z externí promìnné, jako v pùvodním kódu
        rotationAngle += (direction ? 1.0f : -1.0f) * rotationSpeed * deltaTime;

        // Zde voláme metodu update scény, která by rotaci aplikovala na objekt
        scene->update(deltaTime);

        // Render
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        scene->render();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

// --- STATICKÉ CALLBACK FUNKCE ---
void Application::error_callback(int error, const char* description) {
    fprintf(stderr, "GLFW Error: %s\n", description);
}

void Application::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    // Pùvodní funkènost obsluhy kláves
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GL_TRUE);

    if (action == GLFW_PRESS) {
        // Zmìna smìru (používá externí promìnné)
        if (key == 262) { // ARROW_RIGHT
            direction = false;
            printf("Zmena smeru: doleva\n");
        }
        else if (key == 263) { // ARROW_LEFT
            direction = true;
            printf("Zmena smeru: doprava\n");
        }
        // Zmìna rychlosti (používá externí promìnné)
        if (key == 265) { // ARROW_UP
            rotationSpeed *= 2;
            if (rotationSpeed > 2000.f) rotationSpeed = 2000.f;
            printf("Rychlost: %.2f\n", rotationSpeed);
        }
        else if (key == 264) { // ARROW_DOWN
            rotationSpeed /= 2;
            if (rotationSpeed < 1.f) rotationSpeed = 1.f;
            printf("Rychlost: %.2f\n", rotationSpeed);
        }
    }
}

void Application::size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}