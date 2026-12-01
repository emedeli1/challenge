// Pruebas del ejercicio 6: el mejor aviso para mí, el más reciente (best_for)
#include <ejercicios/pruebas/prueba.hpp>

namespace {

Sighting seen(std::uint8_t index, float x, std::uint32_t tick) {
   return { .who = { .index = index, .gen = 0 }, .where = { x, 0.0f }, .tick = tick };
}

} // namespace

int main() {
   Prueba t{ "Ejercicio 6: el mejor aviso para mí" };

   t.p(1, "lo normal");
   {
      Blackboard bb;
      bb.sightings[0] = seen(1, 100.0f, 50);
      bb.sightings[1] = seen(2, 300.0f, 90);
      bb.sightings[2] = seen(3, 200.0f, 70);
      Sighting const* best{ bb.best_for({ 0.0f, 0.0f }) };
      t.expect("de tres avisos, el más reciente (tick 90), aunque no sea el más cercano"
             , best ? best->who.index : std::uint8_t{ 0 }, std::uint8_t{ 2 });
      t.expect("devuelve un puntero DENTRO de la blackboard, no una copia"
             , best == &bb.sightings[1], true);
      bb.sightings[0].tick = 95;
      t.expect("si otro se pone al día y es más reciente, cambia"
             , bb.best_for({ 0.0f, 0.0f }) == &bb.sightings[0], true);
   }
   {
      Blackboard bb;
      bb.sightings[0] = seen(1, 100.0f, 50);
      bb.sightings[1] = seen(2, 300.0f, 50);
      t.expect("mismo tick: gana el más cercano a mí"
             , bb.best_for({ 290.0f, 0.0f }) == &bb.sightings[1], true);
   }

   t.p(2, "los límites");
   {
      Blackboard bb;
      t.expect("sin avisos: nullptr", bb.best_for({ 0.0f, 0.0f }) == nullptr, true);
      bb.sightings[2] = seen(5, 50.0f, 40);
      t.expect("un solo aviso, aunque no esté en el primer sitio"
             , bb.best_for({ 0.0f, 0.0f }) == &bb.sightings[2], true);
   }
   {
      Blackboard bb;
      bb.sightings[3] = seen(7, 500.0f, 20);
      // the free places hold Sighting{}: tick 0, where {0, 0}. They do not count
      t.expect("un sitio libre no puede ser el mejor, aunque esté en {0, 0}"
             , bb.best_for({ 0.0f, 0.0f }) == &bb.sightings[3], true);
   }
   {
      Blackboard bb;
      bb.sightings[1] = seen(1, 100.0f, 0);
      t.expect("un aviso del tick 0 existe y se devuelve"
             , bb.best_for({ 0.0f, 0.0f }) == &bb.sightings[1], true);
   }
   {
      Blackboard bb;
      bb.sightings[1] = seen(1, 100.0f, 60);
      bb.sightings[2] = seen(2, -100.0f, 60);
      t.expect("mismo tick y a la misma distancia: el primero de la blackboard"
             , bb.best_for({ 0.0f, 0.0f }) == &bb.sightings[1], true);
   }
   {
      Blackboard bb;
      bb.sightings[0] = seen(1, 10.0f, 60);
      bb.sightings[1] = seen(2, 500.0f, 80);
      bb.sightings[2] = seen(3, 20.0f, 60);
      t.expect("un aviso más viejo no gana por estar más cerca"
             , bb.best_for({ 0.0f, 0.0f }) == &bb.sightings[1], true);
   }
}
