// Pruebas del ejercicio 7: referencias que no caducan, y olvidar a quien ya no está
#include <ejercicios/pruebas/prueba.hpp>

namespace {

Sighting seen_by(EntityManager const& EM, Entity const& rival, float x) {
   return { .who = EM.ref(rival), .where = { x, 0.0f }, .tick = 1 };
}

} // namespace

int main() {
   Prueba t{ "Ejercicio 7: referencias que no caducan, y olvidar a quien ya no está" };

   t.p(1, "lo normal");
   {
      EntityManager EM{ 8 };
      Entity& a{ EM.new_entity(CMP_PLAYER) };               // slot 0
      Entity& b{ EM.new_entity(CMP_PLAYER) };               // slot 1
      EntityRef const ra{ EM.ref(a) };
      t.expect("la referencia de la primera: hueco 0", ra.index, std::uint8_t{ 0 });
      t.expect("... generación 0", ra.gen, std::uint8_t{ 0 });
      t.expect("la de la segunda: hueco 1", EM.ref(b).index, std::uint8_t{ 1 });
      t.expect("get da la entidad de la referencia", slot_of(EM, EM.get(ra)), Slot{ 0 });
      EM.destroy_entity(a);
      t.expect("destruida la entidad, su referencia ya no da nada"
             , slot_of(EM, EM.get(ra)), Slot{ -1 });
      Entity& c{ EM.new_entity(CMP_RENDER) };               // another one, in the slot 0
      t.expect("el hueco se reutiliza para otra entidad", slot_of(EM, &c), Slot{ 0 });
      t.expect("la referencia vieja sigue sin dar nada: era de la entidad de antes"
             , slot_of(EM, EM.get(ra)), Slot{ -1 });
      t.expect("la de la entidad nueva sí, con una generación más"
             , EM.ref(c).gen, std::uint8_t{ 1 });
      t.expect("... y get la da", slot_of(EM, EM.get(EM.ref(c))), Slot{ 0 });
   }
   {
      EntityManager EM{ 8 };
      Entity& a{ EM.new_entity(CMP_PLAYER | CMP_PHYSICS) };
      Entity& b{ EM.new_entity(CMP_PLAYER) };
      a.phy.pos = { 5.0f, 5.0f };
      EM.destroy_entity(a);
      t.expect("destroy_entity libera el hueco", EM.entities()[0].cmp.empty(), true);
      t.expect_near("... y lo deja limpio", EM.entities()[0].phy.pos, { 0.0f, 0.0f });
      t.expect("... con una generación más", EM.generation(0), std::uint8_t{ 1 });
      t.expect("las demás entidades no se tocan", EM.entities()[1].cmp.has(CMP_PLAYER)
             , true);
      t.expect("... ni su generación", EM.generation(1), std::uint8_t{ 0 });
      (void)b;
   }
   {
      EntityManager EM{ 8 };
      Entity& a{ EM.new_entity(CMP_PLAYER) };
      Entity& b{ EM.new_entity(CMP_PLAYER) };
      Blackboard bb;
      bb.report(seen_by(EM, a, 10.0f));
      bb.report(seen_by(EM, b, 20.0f));
      EM.destroy_entity(a);
      t.expect("forget_gone dice cuántos olvida (lo nuevo): 1", bb.forget_gone(EM)
             , std::size_t{ 1 });
      t.expect("olvida el aviso del rival que ya no está", bb.sightings[0].used()
             , false);
      t.expect("y deja el del rival que sigue, tal cual", bb.sightings[1].where
             , Vec2{ 20.0f, 0.0f });
   }

   t.p(2, "los límites");
   {
      EntityManager EM{ 8 };
      Entity& b{ EM.new_entity(CMP_PLAYER) };
      EntityRef const rb{ EM.ref(b) };
      t.expect("una referencia a nadie no da nada", slot_of(EM, EM.get(EntityRef{}))
             , Slot{ -1 });
      t.expect("un hueco que no existe (el 200) tampoco"
             , slot_of(EM, EM.get(EntityRef{ .index = 200, .gen = 0 })), Slot{ -1 });
      t.expect("un hueco libre que nunca se usó tampoco"
             , slot_of(EM, EM.get(EntityRef{ .index = 5, .gen = 0 })), Slot{ -1 });
      Entity* seventh{ &b };
      for (int i{}; i < 7; i += 1) { seventh = &EM.new_entity(CMP_RENDER); }
      t.expect("la referencia del último hueco (el 7)", EM.ref(*seventh).index
             , std::uint8_t{ 7 });
      EntityManager const& CEM{ EM };
      t.expect("get también funciona con un EntityManager const"
             , slot_of(EM, CEM.get(rb)), Slot{ 0 });
      EM.destroy_entity(b);
      t.expect("... y con una referencia vieja, no da nada"
             , slot_of(EM, CEM.get(rb)), Slot{ -1 });
   }
   {
      EntityManager EM{ 1 };
      for (int i{}; i < 300; i += 1) {
         Entity& x{ EM.new_entity(CMP_RENDER) };
         EM.destroy_entity(x);
         if (!EM.entities()[0].cmp.empty()) { break; }      // not freed: it cannot go on
      }
      t.expect("tras 300 destrucciones del mismo hueco, la generación da la vuelta (44)"
             , EM.generation(0), std::uint8_t{ 44 });
   }
   {
      EntityManager EM{ 8 };
      Entity& a{ EM.new_entity(CMP_PLAYER) };
      Blackboard bb;
      bb.report(seen_by(EM, a, 10.0f));
      EM.destroy_entity(a);
      Entity& again{ EM.new_entity(CMP_PLAYER) };       // another rival, in the same slot
      bb.report(seen_by(EM, again, 30.0f));
      t.expect("dos avisos: el del rival que se fue y el del que ocupa su hueco"
             , bb.count(), std::size_t{ 2 });
      t.expect("olvida uno: el del que se fue, aunque su hueco esté en uso"
             , bb.forget_gone(EM), std::size_t{ 1 });
      t.expect("el del que ocupa su hueco se queda", bb.sightings[1].where
             , Vec2{ 30.0f, 0.0f });
      t.expect("los sitios libres siguen libres", bb.count(), std::size_t{ 1 });
   }
   {
      EntityManager EM{ 8 };
      Entity& a{ EM.new_entity(CMP_PLAYER) };
      Entity& b{ EM.new_entity(CMP_PLAYER) };
      Blackboard bb;
      bb.report(seen_by(EM, a, 10.0f));
      bb.report(seen_by(EM, b, 20.0f));
      t.expect("si nadie se ha ido, no olvida nada: 0", bb.forget_gone(EM)
             , std::size_t{ 0 });
      EM.destroy_entity(a);
      EM.destroy_entity(b);
      t.expect("si se han ido los dos, olvida 2", bb.forget_gone(EM), std::size_t{ 2 });
      t.expect("... y no queda ninguno", bb.count(), std::size_t{ 0 });
      t.expect("y la segunda vez, 0", bb.forget_gone(EM), std::size_t{ 0 });
   }
}
