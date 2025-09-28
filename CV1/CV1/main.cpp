#include "Application.h"
#include "ModelSettings.h" 
#include <glm/glm.hpp>
#include <iostream> 
#include <vector> 

int main() {

    // Základní posun pro umístění dole: Musíme odečíst cca 2.0 od Y souřadnic
    // (Původní Y=0.0 bude Y=-2.0, což je dole a vycentrováno)
    const float FINAL_Y_OFFSET = -2.0f;

    // --- 1. DEFINICE GEOMETRIE V CÍLOVÉ POZICI ---

    // A. Červený Čtverec (Základna)
    // Horní hrana na Y=2.0 - 2.0 = 0.0, Dolní hrana na Y=0.0 - 2.0 = -2.0 (spodní okraj)
    std::vector<float> data_square = {
        -0.5f, 0.0f, 0.0f,
         0.5f, 0.0f, 0.0f,
         0.5f, -2.0f, 0.0f,
        -0.5f, 0.0f, 0.0f,
         0.5f, -2.0f, 0.0f,
        -0.5f, -2.0f, 0.0f // Úplně dole
    };

    // B. Žlutý Trojúhelník (Střecha)
    // Základna na Y=1.0, Špička na Y=3.0 -> Po posunu: Y=-1.0, Y=1.0
    // Základna na Y=2.0 - 2.0 = 0.0, Špička na Y=3.0 - 2.0 = 1.0
    std::vector<float> data_triangle = {
        -0.6f, 0.0f, 0.0f,
         0.6f, 0.0f, 0.0f,
         0.0f, 1.0f, 0.0f
    };


    // --- 2. DEFINICE KONFIGURACE MODELŮ (Bez offsetu!) ---
    // Nyní předáváme pouze barvu a data.
    std::vector<ModelSettings> all_settings = {

        // MODEL 1: ČERVENÝ ČTVEREC (ZÁKLADNA)
        {
            data_square,
            glm::vec4(1.0f, 0.0f, 0.0f, 1.0f)
            // Žádný třetí parametr!
        },

        // MODEL 2: ŽLUTÝ TROJÚHELNÍK (STŘECHA)
        {
            data_triangle,
            glm::vec4(1.0f, 1.0f, 0.0f, 1.0f)
            // Žádný třetí parametr!
        }
    };

    // --- 3. SPUŠTĚNÍ ---
    try {
        Application app(
            1200, 800,
            "Domecek natvrdo bez offsetu",
            Application::DEFAULT_VERTEX_SHADER,
            Application::DEFAULT_FRAGMENT_SHADER,
            all_settings
        );

        app.run();
    }
    catch (const std::runtime_error& e) {
        std::cerr << "Zavazna chyba pri inicializaci aplikace: " << e.what() << std::endl;
        return -1;
    }

    return 0;
}