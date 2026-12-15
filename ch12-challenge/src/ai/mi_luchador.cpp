//========================================================================================
// Tu luchador: el árbol.
//
// Este es el árbol con el que decide tu luchador. El perfil, sus números, está en
// luchador.txt. Empieza igual que «Siempre al ataque»: ir a por el rival y golpear.
// Ese es el que tienes que superar. Mejóralo con lo que ya sabes:
//
//   - una tabla de datos: una fila por nodo, los hijos por encima de su padre y la
//     raíz, la última (mira las de ai/trees.cpp: «Con utilidad» usa un nodo Utility);
//   - las preguntas y las acciones que puedes usar, en ai/players.hpp;
//   - las puntuaciones de las opciones de una Utility, en ai/utility_scores.cpp;
//   - los pesos de cada opción, en luchador.txt: cuánto le gusta cada una a tu luchador;
//   - si la tabla está mal, el juego dice qué falla y en qué fila.
//
// Pruébalo:  make luchador               tu luchador contra «Siempre al ataque»
//            make luchador RIVAL=Cauto   contra el estilo Cauto, con utilidad
//            make run, y la tecla M      el rojo juega con tu luchador
//========================================================================================
#include <array>
#include <ai/players.hpp>
#include <ai/trees.hpp>
#include <ai/utility.hpp>

namespace {

using enum NodeKind;

constexpr std::array<BtNodeDesc, 7> MY_ROWS {{
     /* 0 */ { .kind = Check,    .what = OFF_STAGE }
   , /* 1 */ { .kind = Act,      .what = RECOVER }
   , /* 2 */ { .kind = While,    .name = "MIENTRAS", .children = { 0, 1 } }
   , /* 3 */ { .kind = Act,      .what = APPROACH }
   , /* 4 */ { .kind = Act,      .what = STRIKE }
   , /* 5 */ { .kind = Sequence, .name = "Pelear", .children = { 3, 4 } }
   , /* 6 */ { .kind = Priority, .name = "Mi luchador", .children = { 2, 5 } }
}};

} // namespace

TreeTable const MY_TREE{ "Mi luchador", MY_ROWS };
