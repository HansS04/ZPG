#include "Application.h"
#include "Scene.h"
#include "DrawableObject.h" 
#include "CameraController.h" // Klíèová závislost na Controlleru
#include "Camera.h"         // Závislost na Modelu (pro size_callback)
#include "Shader.h"         // Pro inicializaci shaderu
#include <stdexcept>
#include <glm/glm.hpp> 
#include <vector>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <random>
#include <ctime>
#include <glm/gtc/constants.hpp>


#include "plain.h"
#include "tree.h" 
#include "bushes.h"
#include "bench.h" 




// --- PLACEHOLDER ZÁVISLOSTI (zde by byly hlavièky modelù jako sphere.h) ---
// Pøedpokládané externí modely/konstanty pro setupScény
extern const float SPHERE_VERTICES[];
extern const size_t SPHERE_VERTICES_SIZE;
extern const float PLAIN_VERTICES[];
extern const size_t PLAIN_VERTICES_SIZE;

// --- EXTERNÍ PROMÌNNÉ PRO ANIMACI ---
float rotationSpeed = 5.0f;
float rotationAngle = 0.0f;
bool direction = false;

// --- TESTOVACÍ ÈTVEREC PRO SCÉNU 0 ---
// 6 vertexù, 3x pozice + 3x normála = 36 floatù
const float TEST_QUAD[] = {
    // Pozice (X, Y, Z)     Normála (X, Y, Z)
    -1.0f, -1.0f, 0.0f,     0.0f, 0.0f, 1.0f,
     1.0f, -1.0f, 0.0f,     0.0f, 0.0f, 1.0f,
     1.0f,  1.0f, 0.0f,     0.0f, 0.0f, 1.0f,

    -1.0f, -1.0f, 0.0f,     0.0f, 0.0f, 1.0f,
     1.0f,  1.0f, 0.0f,     0.0f, 0.0f, 1.0f,
    -1.0f,  1.0f, 0.0f,     0.0f, 0.0f, 1.0f
};
const size_t TEST_QUAD_SIZE = sizeof(TEST_QUAD);


// --- VÝCHOZÍ SHADERY ---
const std::string Application::DEFAULT_VERTEX_SHADER = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

out vec3 Normal;
out vec3 FragPos;

uniform mat4 u_ModelMatrix;
uniform mat4 u_ViewMatrix;
uniform mat4 u_ProjectionMatrix;

void main() {
    FragPos = vec3(u_ModelMatrix * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(u_ModelMatrix))) * aNormal;  
    gl_Position = u_ProjectionMatrix * u_ViewMatrix * u_ModelMatrix * vec4(aPos, 1.0);
}
)";

const std::string Application::DEFAULT_FRAGMENT_SHADER = R"(
#version 330 core
out vec4 FragColor;

in vec3 Normal;
in vec3 FragPos;

uniform vec4 u_Color;

// Jednoduché ambientní svìtlo
void main() {
    float ambientStrength = 0.3;
    vec3 lightDir = normalize(vec3(0.5, 1.0, 0.5));
    vec3 lightColor = vec3(1.0, 1.0, 1.0);
    
    // Difúzní složka
    float diff = max(dot(Normal, lightDir), 0.0);
    vec3 diffuse = lightColor * diff;
    
    // Celková barva
    vec3 result = (ambientStrength * lightColor + diffuse) * u_Color.rgb;
    FragColor = vec4(result, u_Color.a);
}
)";

// ----------------------------------------------------------------------
// Implementace Application
// ----------------------------------------------------------------------

Application::Application(int width, int height, const std::string& title) {
    // 1. Inicializace GLFW a GLEW
    if (!glfwInit())
        throw std::runtime_error("Failed to initialize GLFW");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(width, height, title.c_str(), NULL, NULL);
    if (!window) {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window");
    }

    glfwMakeContextCurrent(window);
    glfwSetWindowUserPointer(window, this); // Dùležité pro statické callbacky

    // 2. Nastavení Callbackù
    glfwSetFramebufferSizeCallback(window, size_callback);
    glfwSetKeyCallback(window, key_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetScrollCallback(window, scroll_callback); // ZACHYCENÍ SCROLLU

    // 3. Inicializace GLEW
    if (glewInit() != GLEW_OK)
        throw std::runtime_error("Failed to initialize GLEW");

    glEnable(GL_DEPTH_TEST);
    glViewport(0, 0, width, height);

    // 4. Inicializace Scény
    setupScenes();
    loadScene(0);
}

Application::~Application() {
    glfwTerminate();
}

void Application::run() {
    float lastTime = 0.0f;
    while (!glfwWindowShouldClose(window)) {
        float currentTime = (float)glfwGetTime();
        float deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        processInput(window, deltaTime);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        if (scene) {
            scene->update(deltaTime, currentScene);
            scene->render();
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

// ----------------------------------------------------------------------
// Zpracování Vstupu (delegováno na Controller)
// ----------------------------------------------------------------------

void Application::processInput(GLFWwindow* window, float deltaTime) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (!scene) return;

    // !!! DELEGACE: Veškerý pohyb klávesnicí jde na Controller !!!
    CameraController& controller = scene->getCameraController();

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        controller.processKeyboard(CameraController::Movement::FORWARD, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        controller.processKeyboard(CameraController::Movement::BACKWARD, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        controller.processKeyboard(CameraController::Movement::LEFT, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        controller.processKeyboard(CameraController::Movement::RIGHT, deltaTime);
    }

    // Zmìna scény
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) loadScene(1);
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) loadScene(2);
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) loadScene(3);
    if (glfwGetKey(window, GLFW_KEY_0) == GLFW_PRESS) loadScene(0);
}

// ----------------------------------------------------------------------
// Statické Callbacky (pøesmìrování na instanci a Controller)
// ----------------------------------------------------------------------

void Application::error_callback(int error, const char* description) {
    std::cerr << "GLFW Error " << error << ": " << description << std::endl;
}

void Application::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    // Zde obvykle nic není, klávesnice se øeší v processInput
}

void Application::mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));

    if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        if (action == GLFW_PRESS) {
            app->rightButtonPressed = true;
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        }
        else if (action == GLFW_RELEASE) {
            app->rightButtonPressed = false;
            app->firstMouse = true;
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        }
    }
}

void Application::cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));

    if (app->firstMouse) {
        app->lastX = (float)xpos;
        app->lastY = (float)ypos;
        app->firstMouse = false;
    }

    float xoffset = (float)xpos - app->lastX;
    float yoffset = (float)ypos - app->lastY; // Y je invertované pro kamery

    app->lastX = (float)xpos;
    app->lastY = (float)ypos;

    if (app->rightButtonPressed && app->scene) {
        // !!! DELEGACE: Pohyb myší jde na Controller !!!
        app->scene->getCameraController().processMouseMovement(xoffset, yoffset, true);
    }
}

void Application::scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));

    if (app && app->scene) {
        // !!! DELEGACE: Scroll myší jde na Controller !!!
        app->scene->getCameraController().processScroll((float)yoffset);
    }
}

void Application::size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);

    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));

    if (app && app->scene && height > 0) {
        // 1. Nastavení raw dat (Aspect Ratio)
        app->scene->getCamera().setAspectRatio((float)width, (float)height);
        // 2. Vynucení pøepoètu matice projekce a notifikace Observerù
        app->scene->getCamera().updateMatrices();
    }
}

// ----------------------------------------------------------------------
// Logika Scén
// ----------------------------------------------------------------------

void Application::setupScenes() {
    sceneInitializers.push_back([this](Scene* s) { setupScene0(s); });
    sceneInitializers.push_back([this](Scene* s) { setupScene1(s); });
    sceneInitializers.push_back([this](Scene* s) { setupScene2(s); });
    sceneInitializers.push_back([this](Scene* s) { setupScene3(s); });
}

void Application::loadScene(int index) {
    if (index == currentScene) return;

    if (index >= 0 && index < sceneInitializers.size()) {
        scene = std::make_unique<Scene>();
        scene->createShaders(DEFAULT_VERTEX_SHADER, DEFAULT_FRAGMENT_SHADER);

        // Vytvoøíme základní scénu
        sceneInitializers[index](scene.get());

        currentScene = index;
        std::cout << "Nactena scena: " << index << std::endl;
    }
}

void Application::setupScene0(Scene* s) {
    // Jednoduchý ètverec, kamera na pozici (0, 1, 3)
    s->addObject(TEST_QUAD, TEST_QUAD_SIZE, glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
    DrawableObject* obj = s->getFirstObject();
    if (obj) {
        obj->getTransformation().translate(glm::vec3(0.0f, 1.0f, 0.0f));
    }
}


// Application.cpp

void Application::setupScene1(Scene* s) {
    // --- Nastavení parametrù møížky a velikosti ---
    const float FIELD_SIZE = 50.0f; // Velikost scény (plocha -25.0 do 25.0)

    // Zahuštìní møížky: menší mezery pro hustìjší les.
    const float SPACING_X = 2.0f;  // Mezera mezi objekty v X (sníženo z 5.0)
    const float SPACING_Z = 2.0f;  // Mezera mezi objekty v Z (sníženo z 5.0)

    const float START_X = -24.0f;  // Poèáteèní X pozice
    const float START_Z = -24.0f;  // Poèáteèní Z pozice

    // Zvýšení poètu objektù pro pokrytí plochy 50x50
    const int NUM_COLUMNS = 25; // 25 * 2.0 = 50
    const int NUM_ROWS = 25;    // 25 * 2.0 = 50

    // Poèáteèní index pro první objekt (zemì)
    size_t current_object_index = 0;

    // --- 1. ZEM (PLAIN) ---
    s->addObject(plain, sizeof(plain), glm::vec4(0.1f, 0.5f, 0.1f, 1.0f));

    DrawableObject* plainObj = s->getObject(current_object_index);
    if (plainObj) {
        // Model plain[] je 2x2. Zvìtšíme na FIELD_SIZE * FIELD_SIZE (50x50)
        float scaleFactor = FIELD_SIZE / 2.0f;
        plainObj->getTransformation().scale(glm::vec3(scaleFactor, 1.0f, scaleFactor));
    }
    current_object_index++;

    // --- 2. LES - (25*25) OBJEKTÙ = 625 objektù! (Møížkové uspoøádání) ---
    glm::vec4 tree_color(0.2f, 0.4f, 0.2f, 1.0f);
    glm::vec4 bush_color(0.1f, 0.3f, 0.1f, 1.0f);

    for (int r = 0; r < NUM_ROWS; ++r) {
        for (int c = 0; c < NUM_COLUMNS; ++c) {

            float posX = START_X + (float)c * SPACING_X;
            float posZ = START_Z + (float)r * SPACING_Z;

            // Prokládání stromù a keøù, celkem 625 objektù
            if ((r + c) % 2 == 0) {
                // --- STROM (Menší a bez rotace) ---
                s->addObject(tree, sizeof(tree), tree_color);
                DrawableObject* currentTree = s->getObject(current_object_index);
                if (currentTree) {
                    currentTree->getTransformation()
                        // Zmenšené mìøítko (napø. 0.5f - pøizpùsobte dle velikosti modelu tree)
                        .scale(glm::vec3(0.5f, 0.5f, 0.5f))
                        // **ODEBRÁNO: .rotate(...)**
                        .translate(glm::vec3(posX, 0.0f, posZ));
                }
            }
            else {
                // --- KEØ (Menší a bez rotace) ---
                s->addObject(bushes, sizeof(bushes), bush_color);
                DrawableObject* currentBush = s->getObject(current_object_index);
                if (currentBush) {
                    currentBush->getTransformation()
                        // Menší mìøítko (napø. 0.25f - pøizpùsobte dle velikosti modelu bushes)
                        .scale(glm::vec3(0.25f, 0.25f, 0.25f))
                        // **ODEBRÁNO: .rotate(...)**
                        // Mírné posunutí, aby keøe vyplnily prázdný prostor v møížce
                        .translate(glm::vec3(posX + 1.0f, 0.0f, posZ + 1.0f));
                }
            }
            current_object_index++;
        }
    }


    // --- 3. NASTAVENÍ KAMERY pro First-Person pohled ---
    // Kamera umístìna uprostøed scény, mírnì nad zemí (1.8m jako výška oèí)
    s->getCamera().setPosition(glm::vec3(0.0f, 1.8f, 0.0f));
    s->getCamera().updateMatrices();
}

void Application::setupScene2(Scene* s) {
    // Placeholder
}

// --- Kód pro Application.cpp (upravená metoda setupScene4) ---

// Ujistìte se, že máte extern deklaraci pro BENCH_DATA_SIZE
extern const size_t BENCH_DATA_SIZE;


/**
 * @brief Inicializace Scény 4: Dvì øidší a užší aleje, velmi úzká béžová cesta.
 * Scéna je výraznì prodloužena, aby se zdùraznila hloubka.
 * @param scene Ukazatel na objekt scény.
 */
void Application::setupScene3(Scene* scene) {
    // === KONSTANTY ===
    const glm::vec4 BROWN = glm::vec4(0.55f, 0.27f, 0.07f, 1.0f);   // Lavièka
    const glm::vec4 BEIGE = glm::vec4(0.85f, 0.75f, 0.60f, 1.0f);   // Cesta
    const glm::vec4 EDGE_GREEN = glm::vec4(0.2f, 0.6f, 0.2f, 1.0f); // Okraje
    const glm::vec4 TREE_BUSH_COLOR = glm::vec4(0.1f, 0.4f, 0.1f, 1.0f); // Stromy/Keøe

    const float TREE_SCALE = 0.3f;  // Zachována menší velikost stromù
    const float BENCH_SCALE = 0.7f; // Zachována menší velikost lavièek

    const int NUM_TREES = 25;       // Poèet stromù na stranu
    const int NUM_BENCHES = 5;      // Poèet lavièek na stranu

    // ZMÌNA 1: UŽŠÍ CESTA A ALEJE
    const float PATH_WIDTH = 2.0f;  // Velmi úzká cesta (z 3.0f na 2.0f)
    const float ALLEY_X_POS = 3.5f; // Užší alej (stromy blíže ke støedu)

    // ZMÌNA 2: DELŠÍ SCÉNA -> HLOUBKA
    const float SCENE_LENGTH = 160.0f; // Zdvojnásobení délky pro hloubku (z 80.0f na 160.0f)

    // ZMÌNA 3: Z-FIGHTING FIX
    const float PATH_Y_OFFSET = 0.001f; // Posun cesty a lavièek o malou hodnotu nahoru

    // === 1. VYTVOØENÍ ZEMÌ (ROVINY) ===

    // A. Zelené Okraje (celková plocha, škálovaná)
    scene->addObject(plain, sizeof(plain), EDGE_GREEN);
    DrawableObject* groundObj = scene->getObject(scene->getObjectCount() - 1);
    // Nastavení velikosti pro delší scénu (škálovací faktor v Z je polovina délky)
    groundObj->getTransformation().scale(glm::vec3(15.0f, 1.0f, SCENE_LENGTH / 2.0f));

    // B. Béžová Cesta (úzký pruh uprostøed)
    scene->addObject(plain, sizeof(plain), BEIGE);
    DrawableObject* pathObj = scene->getObject(scene->getObjectCount() - 1);
    // Nastavení velikosti pro delší scénu
    pathObj->getTransformation().scale(glm::vec3(PATH_WIDTH / 2.0f, 1.0f, SCENE_LENGTH / 2.0f));
    // Posun cesty mírnì nad zelenou zem (oprava pro kolizi)
    pathObj->getTransformation().translate(glm::vec3(0.0f, PATH_Y_OFFSET, 0.0f));

    // === 2. ROZMÍSTÌNÍ STROMÙ (2 x 25) ===
    // Øidší rozestupy stromù po celé délce nové, delší scény
    const float TREE_SPACING = SCENE_LENGTH / NUM_TREES;
    float currentTreeZ = -(SCENE_LENGTH / 2.0f) + (TREE_SPACING / 2.0f); // Centrování prvního stromu

    for (int i = 0; i < NUM_TREES; ++i) {
        // LEVÁ ALEJ
        scene->addObject(tree, sizeof(tree), TREE_BUSH_COLOR);
        DrawableObject* treeL = scene->getObject(scene->getObjectCount() - 1);
        treeL->getTransformation().translate(glm::vec3(-ALLEY_X_POS, 0.0f, currentTreeZ));
        treeL->getTransformation().scale(glm::vec3(TREE_SCALE));

        // PRAVÁ ALEJ
        scene->addObject(tree, sizeof(tree), TREE_BUSH_COLOR);
        DrawableObject* treeR = scene->getObject(scene->getObjectCount() - 1);
        treeR->getTransformation().translate(glm::vec3(ALLEY_X_POS, 0.0f, currentTreeZ));
        treeR->getTransformation().scale(glm::vec3(TREE_SCALE));

        currentTreeZ += TREE_SPACING;
    }

    // === 3. ROZMÍSTÌNÍ LAVIÈEK A KEØÙ (2 x 5) ===
    // Lavièky jsou rozloženy po celé délce scény, ale je jich jen 5
    const float BENCH_SPACING = SCENE_LENGTH / (NUM_BENCHES + 1);
    float currentBenchZ = -(SCENE_LENGTH / 2.0f) + BENCH_SPACING;
    const float BENCH_X_OFFSET = PATH_WIDTH / 2.0f + 0.2f; // Tìsnì vedle cesty

    for (int i = 0; i < NUM_BENCHES; ++i) {
        // LEVÁ STRANA
        scene->addObject(bench, BENCH_DATA_SIZE, BROWN);
        DrawableObject* benchL = scene->getObject(scene->getObjectCount() - 1);
        // Lavièka je na PATH_Y_OFFSET, aby nekolidovala s trávou
        benchL->getTransformation().translate(glm::vec3(-BENCH_X_OFFSET - 0.75f, PATH_Y_OFFSET, currentBenchZ));
        benchL->getTransformation().scale(glm::vec3(BENCH_SCALE));
        benchL->getTransformation().rotate(glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f));

        // Keø
        scene->addObject(bushes, sizeof(bushes), TREE_BUSH_COLOR);
        DrawableObject* bushL = scene->getObject(scene->getObjectCount() - 1);
        bushL->getTransformation().translate(glm::vec3(-BENCH_X_OFFSET - 2.5f, 0.0f, currentBenchZ));
        bushL->getTransformation().scale(glm::vec3(BENCH_SCALE));

        // PRAVÁ STRANA
        scene->addObject(bench, BENCH_DATA_SIZE, BROWN);
        DrawableObject* benchR = scene->getObject(scene->getObjectCount() - 1);
        benchR->getTransformation().translate(glm::vec3(BENCH_X_OFFSET + 0.75f, PATH_Y_OFFSET, currentBenchZ));
        benchR->getTransformation().scale(glm::vec3(BENCH_SCALE));
        benchR->getTransformation().rotate(glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));

        // Keø
        scene->addObject(bushes, sizeof(bushes), TREE_BUSH_COLOR);
        DrawableObject* bushR = scene->getObject(scene->getObjectCount() - 1);
        bushR->getTransformation().translate(glm::vec3(BENCH_X_OFFSET + 2.5f, 0.0f, currentBenchZ));
        bushR->getTransformation().scale(glm::vec3(BENCH_SCALE));

        currentBenchZ += BENCH_SPACING;
    }

    // === 4. NASTAVENÍ KAMERY ===
    // Kamera posunuta blíže k zemi, aby zdùraznila hloubku a dlouhou cestu
    scene->getCamera().setPosition(glm::vec3(0.0f, 1.5f, 10.0f));
}