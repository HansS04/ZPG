// Zahrnutí hlavičkových souborů pro potřebné knihovny.
// Tyto soubory poskytují funkce pro grafiku, správu oken a matematické operace.

//Include GLEW - OpenGL Extension Wrangler Library.
// Zajišťuje, že program může používat nejnovější dostupné funkce OpenGL.
#include <GL/glew.h>

//Include GLFW - Graphics Library Framework.
// Knihovna pro vytváření a správu oken, OpenGL kontextu a vstupů z klávesnice/myši.
#include <GLFW/glfw3.h>

//Include GLM - OpenGL Mathematics.
// Knihovna pro vektorové a maticové operace, potřebné pro 3D transformace.
#include <glm/vec3.hpp> // glm::vec3 - vektor o 3 složkách
#include <glm/vec4.hpp> // glm::vec4 - vektor o 4 složkách
#include <glm/mat4x4.hpp> // glm::mat4 - matice 4x4
#include <glm/gtc/matrix_transform.hpp> // Funkce pro transformace (rotace, posun, škálování)
#include <glm/gtc/type_ptr.hpp> // Funkce pro převod GLM typů na C++ pole (potřebné pro uniformy)

//Include the standard C++ headers
#include <stdlib.h> // Standardní C knihovna pro funkce jako exit()
#include <stdio.h>  // Standardní C knihovna pro vstup a výstup (např. printf)


// Konstanty pro kódy kláves, ačkoli GLFW má vlastní definice (GLFW_KEY_UP atd.).
#define ARROW_UP 265
#define ARROW_DOWN 264
#define ARROW_RIGHT 262
#define ARROW_LEFT 263

// Globální proměnné pro řízení rotace trojúhelníku.
float rotationSpeed = 40.0f;
float rotationAngle = 0.0f; // Aktuální úhel rotace
bool direction = false;     // False = doleva, True = doprava

// Pole s daty vrcholů (vertex data) trojúhelníku. Každé 3 hodnoty tvoří jeden vrchol.
float points[] = {
	 -0.5f, 0.5f, 0.0f,  // Vrchol 1 (X, Y, Z)
	 0.5f, -0.5f, 0.0f,  // Vrchol 2
	-0.5f, -0.5f, 0.0f   // Vrchol 3
};

// Zdrojový kód vertex shaderu.
// Zpracovává jednotlivé vrcholy a transformuje jejich pozici.
const char* vertex_shader =
"#version 330\n"
"layout(location=0) in vec3 vp;" // Vstupní proměnná (vertex position) z VBO, na pozici 0.
"void main () {"
"     gl_Position = vec4 (vp, 1.0);" // Nastavuje konečnou pozici vrcholu. Tady jen kopíruje vstupní data.
"}";

// Zdrojový kód fragment shaderu.
// Zpracovává jednotlivé pixely a určuje jejich barvu.
const char* fragment_shader =
"#version 330\n"
"out vec4 fragColor;" // Výstupní proměnná (barva pixelu).
"void main () {"
"     fragColor = vec4 (1.0, 1.0, 0.0, 1.0);" // Nastavuje barvu na žlutou (R=1, G=1, B=0, A=1).
"}";


// Callback funkce pro obsluhu událostí GLFW.

// Funkce pro tisk chyb z GLFW.
static void error_callback(int error, const char* description) { fputs(description, stderr); }

// Funkce pro obsluhu stisků kláves.
static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
		glfwSetWindowShouldClose(window, GL_TRUE);

	// Změna směru rotace na základě stisku šipek doleva/doprava.
	if (key == ARROW_RIGHT && action == GLFW_PRESS)
	{
		direction = false;
		printf("Zmena smeru: doleva\n");
	}
	else if (key == ARROW_LEFT && action == GLFW_PRESS)
	{
		direction = true;
		printf("Zmena smeru: doprava\n");
	}

	// Změna rychlosti rotace na základě stisku šipek nahoru/dolů.
	if (key == ARROW_UP && action == GLFW_PRESS)
	{
		rotationSpeed *= 2;
		if (rotationSpeed > 2000.f) rotationSpeed = 2000.f; // Omezení maximální rychlosti
	}
	else if (key == ARROW_DOWN && action == GLFW_PRESS)
	{
		rotationSpeed /= 2;
		if (rotationSpeed < 1.f) rotationSpeed = 1.f; // Omezení minimální rychlosti
	}
}


// Tato funkce je v kódu definována, ale není volána. Sloužila by pro jiný způsob úpravy rychlosti.
float updateSpeed(bool status, float speed) {
	if (status) {
		if (speed == 0) {
			return speed += 2;
		}
		return speed * 2;
	}
	else {
		return speed / 2;
	}
}

// Ostatní callback funkce pro sledování stavu okna.
static void window_focus_callback(GLFWwindow* window, int focused) { printf("window_focus_callback \n"); }
static void window_iconify_callback(GLFWwindow* window, int iconified) { printf("window_iconify_callback \n"); }

// Funkce volaná při změně velikosti okna.
// Je důležité aktualizovat glViewport, aby se scéna správně přizpůsobila novým rozměrům.
static void window_size_callback(GLFWwindow* window, int width, int height) {
	printf("resize %d, %d \n", width, height);
	glViewport(0, 0, width, height);
}

static void cursor_callback(GLFWwindow* window, double x, double y) { printf("cursor_callback \n"); }
static void button_callback(GLFWwindow* window, int button, int action, int mode) {
	if (action == GLFW_PRESS) printf("button_callback [%d,%d,%d]\n", button, action, mode);
}


// GLM test - definice transformačních matic.
// Tyto matice se používají pro transformaci vrcholů v 3D prostoru.
// V tomto konkrétním kódu sice jsou definovány, ale nejsou posílány do shaderu.

// Projekční matice: Definuje, jak se 3D scéna promítne na 2D obrazovku (perspektiva).
glm::mat4 Projection = glm::perspective(45.0f, 4.0f / 3.0f, 0.01f, 100.0f);

// Matice pohledu (View): Definuje pozici a orientaci kamery v prostoru.
glm::mat4 View = glm::lookAt(
	glm::vec3(10, 10, 10), // Pozice kamery ve World Space
	glm::vec3(0, 0, 0),    // Bod, na který se kamera dívá
	glm::vec3(0, 1, 0)     // Vektor, který definuje směr "nahoru"
);

// Modelová matice: Definuje transformace (posun, rotace, škálování) samotného objektu.
glm::mat4 Model = glm::mat4(1.0f); // Identity matice - objekt je v počátku bez transformace


int main(void)
{
	GLFWwindow* window;
	glfwSetErrorCallback(error_callback);
	if (!glfwInit()) { // Inicializace GLFW
		fprintf(stderr, "ERROR: could not start GLFW3\n");
		exit(EXIT_FAILURE);
	}

	/* // Příklad, jak inicializovat konkrétní verzi OpenGL kontextu (např. 3.3)
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_OPENGL_PROFILE,
	GLFW_OPENGL_CORE_PROFILE);  //*/

	// Vytvoření okna s OpenGL kontextem.
	window = glfwCreateWindow(1200, 800, "ZPG", NULL, NULL);
	if (!window) {
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	// Nastavení vytvořeného kontextu jako aktuálního pro vlákno.
	glfwMakeContextCurrent(window);

	// Povolení V-Sync (synchronizace s obnovovací frekvencí monitoru), aby se předešlo trhání obrazu.
	glfwSwapInterval(1);

	// Nastavení callback funkcí pro zpracování událostí (klávesnice, myš, atd.).
	glfwSetKeyCallback(window, key_callback);
	glfwSetWindowSizeCallback(window, window_size_callback);

	// start GLEW extension handler
	glewExperimental = GL_TRUE;
	glewInit(); // !!! KLÍČOVÝ KROK: Inicializace GLEW po vytvoření OpenGL kontextu.

	// Získání a tisk informací o verzi OpenGL a driveru.
	printf("OpenGL Version: %s\n", glGetString(GL_VERSION));
	printf("Using GLEW %s\n", glewGetString(GLEW_VERSION));
	printf("Vendor %s\n", glGetString(GL_VENDOR));
	printf("Renderer %s\n", glGetString(GL_RENDERER));
	printf("GLSL %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
	int major, minor, revision;
	glfwGetVersion(&major, &minor, &revision);
	printf("Using GLFW %i.%i.%i\n", major, minor, revision);

	int width, height;
	glfwGetFramebufferSize(window, &width, &height);
	glViewport(0, 0, width, height);

	// Vytvoření Vertex Buffer Object (VBO).
	// VBO slouží k uložení dat vrcholů (points) v grafické paměti GPU.
	GLuint VBO = 0;
	glGenBuffers(1, &VBO); // Generuje ID pro VBO.
	glBindBuffer(GL_ARRAY_BUFFER, VBO); // Aktivuje VBO.
	glBufferData(GL_ARRAY_BUFFER, sizeof(points), points, GL_STATIC_DRAW); // Kopíruje data do VBO.

	// Vytvoření Vertex Array Object (VAO).
	// VAO ukládá konfiguraci atributů vrcholů (např. kde v VBO jsou uloženy pozice).
	GLuint VAO = 0;
	glGenVertexArrays(1, &VAO); // Generuje ID pro VAO.
	glBindVertexArray(VAO); // Aktivuje VAO.
	glEnableVertexAttribArray(0); // Povolí atribut vrcholu na pozici 0.
	glBindBuffer(GL_ARRAY_BUFFER, VBO); // Nastaví VBO, ze kterého se mají brát data.
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, NULL); // Definuje layout dat pro atribut 0.

	// Kompilace a propojení shaderů do jednoho programu.
	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertex_shader, NULL);
	glCompileShader(vertexShader);
	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragment_shader, NULL);
	glCompileShader(fragmentShader);
	GLuint shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, fragmentShader);
	glAttachShader(shaderProgram, vertexShader);
	glLinkProgram(shaderProgram); // Propojení shaderů do programu.

	// Hlavní smyčka pro vykreslování (render loop).
	while (!glfwWindowShouldClose(window)) {
		// Čištění bufferů pro novou scénu.
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Aktivace shader programu a VAO.
		glUseProgram(shaderProgram);
		glBindVertexArray(VAO);

		// Vykreslení geometrie z VAO.
		// Režim GL_TRIANGLES vykreslí trojúhelník z 3 vrcholů.
		glDrawArrays(GL_TRIANGLES, 0, 3);

		// Zpracování všech čekajících událostí (jako stisky kláves).
		glfwPollEvents();

		// Výměna předního a zadního bufferu, aby se zobrazení aktualizovalo.
		glfwSwapBuffers(window);
	}

	// Ukončení programu po uzavření okna.
	glfwDestroyWindow(window);
	glfwTerminate();
	exit(EXIT_SUCCESS);
}