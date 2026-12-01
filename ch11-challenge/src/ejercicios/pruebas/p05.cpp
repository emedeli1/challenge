// Pruebas del ejercicio 5: avisar a la escuadra; sin sitio, sustituye al más viejo
#include <ejercicios/pruebas/prueba.hpp>

namespace {

Sighting seen(std::uint8_t index, std::uint8_t gen, float x, std::uint32_t tick) {
   return { .who = { .index = index, .gen = gen }, .where = { x, 0.0f }, .tick = tick };
}

void fill(Blackboard& bb, std::uint32_t t0 = 1) {
   for (std::uint8_t i{}; i < 4; i += 1) {
      bb.report(seen(20 + i, 0, 10.0f * i, t0 + i));
   }
}

} // namespace

int main() {
   Prueba t{ "Ejercicio 5: avisar a la escuadra" };

   t.p(1, "lo normal");
   {
      Blackboard bb;
      bb.report(seen(10, 0, 100.0f, 5));
      t.expect("un aviso nuevo ocupa el primer sitio libre", bb.sightings[0].used()
             , true);
      t.expect("... con sus datos", bb.sightings[0].where, Vec2{ 100.0f, 0.0f });
      bb.report(seen(11, 0, 200.0f, 6));
      t.expect("otro rival, el siguiente sitio", bb.sightings[1].who
             , EntityRef{ .index = 11, .gen = 0 });
      bb.report(seen(10, 0, 150.0f, 9));
      t.expect("el mismo rival: se pone al día donde estaba", bb.sightings[0].where
             , Vec2{ 150.0f, 0.0f });
      t.expect("... y no ocupa otro sitio", bb.count(), std::size_t{ 2 });
   }
   {
      Blackboard bb;
      fill(bb);                                    // places 0..3, ticks 1..4
      bb.report(seen(30, 0, 999.0f, 10));
      t.expect("con los 4 sitios ocupados, un quinto rival no se pierde (lo nuevo)"
             , bb.count(), std::size_t{ 4 });
      bool found{};
      for (Sighting const& s : bb.sightings) { found = found || s.where.x() == 999.0f; }
      t.expect("... su aviso está en la blackboard", found, true);
      t.expect("... sustituye al más viejo: el del sitio 0 (tick 1)"
             , bb.sightings[0].where, Vec2{ 999.0f, 0.0f });
   }

   t.p(2, "los límites");
   {
      Blackboard bb;
      fill(bb, 10);                                // ticks 10..13
      bb.sightings[2].tick = 3;                    // the oldest is in the middle
      bb.report(seen(30, 0, 999.0f, 20));
      t.expect("sustituye al más viejo, esté donde esté: el sitio 2"
             , bb.sightings[2].where, Vec2{ 999.0f, 0.0f });
      t.expect("... y los demás se quedan", bb.sightings[0].where, Vec2{ 0.0f, 0.0f });
      t.expect("... todos", bb.sightings[3].where, Vec2{ 30.0f, 0.0f });
   }
   {
      Blackboard bb;
      for (std::uint8_t i{}; i < 4; i += 1) { bb.report(seen(20 + i, 0, 10.0f * i, 5)); }
      bb.report(seen(30, 0, 999.0f, 20));
      t.expect("si todos son igual de viejos, sustituye al primero"
             , bb.sightings[0].where, Vec2{ 999.0f, 0.0f });
   }
   {
      Blackboard bb;
      fill(bb);
      bb.report(seen(22, 0, 77.0f, 30));
      t.expect("con la blackboard llena, el rival que ya estaba se pone al día"
             , bb.sightings[2].where, Vec2{ 77.0f, 0.0f });
      t.expect("... y no sustituye a nadie: los 4 rivales siguen"
             , bb.sightings[0].who, EntityRef{ .index = 20, .gen = 0 });
   }
   {
      Blackboard bb;
      fill(bb);
      bb.sightings[1] = Sighting{};                // a free place in the middle
      bb.report(seen(40, 0, 55.0f, 30));
      t.expect("un sitio libre en medio: el aviso nuevo va ahí, no sustituye a nadie"
             , bb.sightings[1].where, Vec2{ 55.0f, 0.0f });
      t.expect("... y el más viejo se queda", bb.sightings[0].who
             , EntityRef{ .index = 20, .gen = 0 });
   }
   {
      Blackboard bb;
      bb.report(seen(20, 0, 10.0f, 0));                // seen at tick 0: it is a sighting
      bb.report(seen(21, 0, 20.0f, 7));
      t.expect("un aviso del tick 0 existe: el rival nuevo va a un sitio libre"
             , bb.sightings[1].where, Vec2{ 20.0f, 0.0f });
      t.expect("... y no sustituye a nadie: el del tick 0 se queda"
             , bb.sightings[0].where, Vec2{ 10.0f, 0.0f });
   }
   {
      Blackboard bb;
      bb.report(seen(3, 0, 10.0f, 1));
      bb.report(seen(3, 1, 20.0f, 2));
      t.expect("el mismo hueco con otra generación es OTRO rival: dos avisos"
             , bb.count(), std::size_t{ 2 });
   }
}
