// Pruebas del ejercicio 3: elegir la mejor opción, si empatan la última (choose)
#include <ejercicios/pruebas/prueba.hpp>

namespace {

std::size_t pick(std::initializer_list<std::int32_t> scores, std::size_t doing = NONE) {
   std::vector<std::int32_t> v{ scores };
   return choose(v, doing);
}

} // namespace

int main() {
   Prueba t{ "Ejercicio 3: elegir la mejor opción" };

   t.p(1, "lo normal");
   {
      t.expect("gana la puntuación más alta", pick({ 10, 40, 30 }), std::size_t{ 1 });
      t.expect("si empatan, la última", pick({ 30, 30 }), std::size_t{ 1 });
      t.expect("... aunque haya otra más baja detrás", pick({ 30, 40, 40, 5 }), std::size_t{ 2 });
      t.expect("la que ya hace tiene HYSTERESIS más: 30 + 10 gana a 35"
             , pick({ 30, 35 }, 0), std::size_t{ 0 });
      t.expect("la otra, si es la que hace, también se queda"
             , pick({ 35, 30 }, 1), std::size_t{ 1 });
      t.expect("para cambiar, la nueva tiene que pasar de 40: con 45, cambia"
             , pick({ 30, 45 }, 0), std::size_t{ 1 });
   }

   t.p(2, "los límites");
   {
      t.expect("si todas valen 0, ninguna: NONE", pick({ 0, 0, 0 }), NONE);
      t.expect("sin opciones, NONE", pick({}), NONE);
      t.expect("una sola opción con puntos: esa", pick({ 7 }), std::size_t{ 0 });
      t.expect("un 0 nunca gana un empate: la última con puntos", pick({ 3, 0, 3, 0 })
             , std::size_t{ 2 });
      t.expect("la que ya hace vale 0: no recibe histéresis y no gana"
             , pick({ 0, 5 }, 0), std::size_t{ 1 });
      t.expect("la que ya hace vale 0 y es la única: nada", pick({ 0, 0 }, 1), NONE);
      t.expect("con la histéresis empatan: gana la última, la que hace"
             , pick({ 40, 30 }, 1), std::size_t{ 1 });
      t.expect("... y si la que hace es la primera, también gana la última"
             , pick({ 30, 40 }, 0), std::size_t{ 1 });
      t.expect("la que ya hace queda por fuera de la lista: no cuenta"
             , pick({ 3, 8 }, 5), std::size_t{ 1 });
   }
}
