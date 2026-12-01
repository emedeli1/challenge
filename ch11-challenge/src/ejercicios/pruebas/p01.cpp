// Pruebas del ejercicio 1: de la tabla al árbol, con una comprobación más (build_bt)
#include <ejercicios/pruebas/prueba.hpp>

using namespace rows;
using enum NodeKind;

int main() {
   Prueba t{ "Ejercicio 1: de la tabla al árbol, con una comprobación más" };

   t.p(1, "lo normal");
   t.expect("la tabla de la escuadra se construye", text_of_build(build_bt(SQUAD_TREE.rows))
          , std::string{ "árbol de 13 nodos" });
   t.expect("la de «Cada uno a lo suyo» también"
          , text_of_build(build_bt(LONE_TREE.rows)), std::string{ "árbol de 9 nodos" });

   std::array<BtNodeDesc, 2> const own {{ OK, { .kind = Inverter, .children = { 1 } } }};
   t.expect("un hijo que es la propia fila"
          , text_of_build(build_bt(own))
          , std::string{ "error en la fila 1: un hijo que aún no existe" });
   std::array<BtNodeDesc, 6> const five {{ OK, OK, OK, OK, OK
      , { .kind = Sequence, .children = { 0, 1, 2, 3, 4 } } }};
   t.expect("5 hijos: un nodo guarda 4 como mucho"
          , text_of_build(build_bt(five))
          , std::string{ "error en la fila 5: demasiados hijos" });
   std::array<BtNodeDesc, 2> const empty_seq {{ OK, { .kind = Sequence } }};
   t.expect("una secuencia sin hijos"
          , text_of_build(build_bt(empty_seq))
          , std::string{ "error en la fila 1: no tiene los hijos que pide su tipo" });
   std::array<BtNodeDesc, 2> const none {{ OK, { .kind = Repeat, .n = 0
      , .children = { 0 } } }};
   t.expect("un Repetir que repite 0 veces es un error (lo nuevo)"
          , text_of_build(build_bt(none))
          , std::string{ "error en la fila 1: un Repetir que repite 0 veces" });
   std::array<BtNodeDesc, 2> const one {{ OK, { .kind = Repeat, .n = 1
      , .children = { 0 } } }};
   t.expect("un Repetir que repite 1 vez está bien"
          , text_of_build(build_bt(one)), std::string{ "árbol de 2 nodos" });

   t.p(2, "los límites");
   std::array<BtNodeDesc, 0> const empty{};
   t.expect("sin filas: la tabla está vacía"
          , text_of_build(build_bt(empty))
          , std::string{ "error en la fila 0: la tabla está vacía" });
   std::array<BtNodeDesc, 33> too_many{};
   too_many.fill(OK);
   t.expect("33 filas: demasiados nodos"
          , text_of_build(build_bt(too_many))
          , std::string{ "error en la fila 32: demasiados nodos" });
   std::array<BtNodeDesc, 5> const four {{ OK, OK, OK, OK
      , { .kind = Sequence, .children = { 0, 1, 2, 3 } } }};
   t.expect("4 hijos: un nodo los guarda"
          , text_of_build(build_bt(four)), std::string{ "árbol de 5 nodos" });
   std::array<BtNodeDesc, 2> const later {{ { .kind = Inverter, .children = { 1 } }, OK }};
   t.expect("un hijo que está más abajo"
          , text_of_build(build_bt(later))
          , std::string{ "error en la fila 0: un hijo que aún no existe" });

   // A row with several mistakes: the first check that fails, in the order of the rules
   std::array<BtNodeDesc, 2> const r1 {{ OK, { .kind = Repeat, .n = 0
      , .children = { 1 } } }};
   t.expect("Repetir con 0 y un hijo que no existe: primero el hijo"
          , text_of_build(build_bt(r1))
          , std::string{ "error en la fila 1: un hijo que aún no existe" });
   std::array<BtNodeDesc, 3> const r2 {{ OK, OK, { .kind = Repeat, .n = 0
      , .children = { 0, 1 } } }};
   t.expect("Repetir con 0 y dos hijos: primero los hijos que pide su tipo"
          , text_of_build(build_bt(r2))
          , std::string{ "error en la fila 2: no tiene los hijos que pide su tipo" });
   std::array<BtNodeDesc, 6> const r3 {{ OK, OK, OK, OK, OK
      , { .kind = Repeat, .n = 0, .children = { 0, 1, 2, 3, 4 } } }};
   t.expect("Repetir con 0 y 5 hijos: primero demasiados hijos"
          , text_of_build(build_bt(r3))
          , std::string{ "error en la fila 5: demasiados hijos" });
   std::array<BtNodeDesc, 3> const two {{ { .kind = Repeat, .n = 0, .children = {} }
      , OK, { .kind = Repeat, .n = 0, .children = { 1 } } }};
   t.expect("dos errores: dice el de la fila de más arriba"
          , text_of_build(build_bt(two))
          , std::string{ "error en la fila 0: no tiene los hijos que pide su tipo" });
   std::array<BtNodeDesc, 3> const seq0 {{ OK, OK, { .kind = Sequence, .n = 0
      , .children = { 0, 1 } } }};
   t.expect("el 0 solo es un error en un Repetir: una secuencia con n = 0 está bien"
          , text_of_build(build_bt(seq0)), std::string{ "árbol de 3 nodos" });
   std::array<BtNodeDesc, 3> const no_q {{ OK, { .kind = Check, .what = 3, .n = 0 }, OK }};
   t.expect("una pregunta que no existe, en la fila 1"
          , text_of_build(build_bt(no_q))
          , std::string{ "error en la fila 1: una pregunta que no existe" });
}
