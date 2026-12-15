//========================================================================================
// Ejercicio 3: elegir: si empatan, la última
//
// TIENES QUE ESCRIBIR: choose, en ❂❂ Your code ❂❂.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej03`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej03`.
//========================================================================================
#include <ai/utility.hpp>

std::size_t
choose(std::span<std::int32_t const> scores, std::size_t doing) {
    std::size_t best{ NONE };
    std::int32_t best_score{ 0 };
    for (std::size_t i{}; i < scores.size(); i += 1) {
        std::int32_t score{ scores[i] };//fix F no estaba la linea
        if (score > 0 && i == doing) { score += HYSTERESIS; } //fix F: no estaba i==doing y fix E estaba puesto best_score en vez de score
        if (score >= best_score) { //fix E: scores[i].scores esta mal puesto 
            best = i; //fix E: no estaba puesto i
            best_score = score; // fix E: mismo error de scores[i]
        }
        if(best_score == 0) { best = NONE; } //fix F: faltaba la linea
    }
    return best;
}