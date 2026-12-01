// Pruebas del ejercicio 10: las bolas pintan a todos los rivales que tocan (balls_hit)
#include <ejercicios/pruebas/prueba.hpp>

namespace {

Entity& player(SceneGame& game, int id) {
   Entity* found{ nullptr };
   Probe::EM(game).for_each_matching(CMP_PLAYER, [&](Entity& e) {
      if (e.ai.id == id) { found = &e; }
   });
   return *found;
}

void shoot_at(SceneGame& game, Vec2 where, std::uint8_t team) {
   (void)Probe::balls(game).alloc({ .pos = where, .vel = {}, .team = team, .ticks = 50 });
}

constexpr Vec2 SPOT{ 300.0f, 360.0f };

} // namespace

int main() {
   Prueba t{ "Ejercicio 10: las bolas pintan" };

   t.p(1, "lo normal");
   {
      SceneGame game{ 3, SQUAD_TREE, LONE_TREE };
      player(game, 4).phy.pos = SPOT;                    // a red player
      shoot_at(game, SPOT, 0);                           // a blue ball
      Probe::hit(game);
      t.expect("la bola azul pinta al rojo: le queda 1", player(game, 4).player.health
             , std::int32_t{ 1 });
      t.expect("... y la bola acaba", Probe::balls(game).in_use(), std::size_t{ 0 });
      shoot_at(game, SPOT, 0);
      Probe::hit(game);
      t.expect("un segundo impacto lo deja fuera de la partida"
             , game.player(4) == nullptr, true);
   }
   {
      SceneGame game{ 3, SQUAD_TREE, LONE_TREE };
      player(game, 4).phy.pos = SPOT;
      player(game, 5).phy.pos = SPOT;                    // two rivals, in the same place
      shoot_at(game, SPOT, 0);
      Probe::hit(game);
      t.expect("una bola pinta a TODOS los rivales que toca (lo nuevo): a los dos"
             , player(game, 4).player.health * 10 + player(game, 5).player.health, 11);
      t.expect("... y la bola acaba, una sola vez", Probe::balls(game).in_use()
             , std::size_t{ 0 });
   }

   t.p(2, "los límites");
   {
      SceneGame game{ 3, SQUAD_TREE, LONE_TREE };
      player(game, 1).phy.pos = SPOT;                    // a blue player
      shoot_at(game, SPOT, 0);                           // its own team's ball
      Probe::hit(game);
      t.expect("una bola no pinta a los de su equipo", player(game, 1).player.health
             , std::int32_t{ 2 });
      t.expect("... y sigue en el aire", Probe::balls(game).in_use(), std::size_t{ 1 });
   }
   {
      SceneGame game{ 3, SQUAD_TREE, LONE_TREE };
      player(game, 4).phy.pos = { 600.0f, 200.0f };
      shoot_at(game, SPOT, 0);
      Probe::hit(game);
      t.expect("una bola lejos de todos no pinta a nadie", player(game, 4).player.health
             , std::int32_t{ 2 });
      t.expect("... y sigue en el aire", Probe::balls(game).in_use(), std::size_t{ 1 });
   }
   {
      SceneGame game{ 3, SQUAD_TREE, LONE_TREE };
      player(game, 1).phy.pos = SPOT;                    // a blue player, in the same place
      player(game, 4).phy.pos = SPOT;                    // and a red one
      shoot_at(game, SPOT, 0);
      Probe::hit(game);
      t.expect("toca a uno de su equipo y a un rival: pinta solo al rival"
             , player(game, 1).player.health * 10 + player(game, 4).player.health, 21);
      t.expect("... y la bola acaba", Probe::balls(game).in_use(), std::size_t{ 0 });
   }
   {
      SceneGame game{ 3, SQUAD_TREE, LONE_TREE };
      Entity& red{ player(game, 4) };
      red.phy.pos        = SPOT;
      red.player.health  = 1;
      shoot_at(game, SPOT, 0);
      shoot_at(game, SPOT, 0);
      Probe::hit(game);
      t.expect("dos bolas sobre un rival con 1: la primera lo saca de la partida"
             , game.player(4) == nullptr, true);
      t.expect("... y la segunda ya no tiene a quién pintar: sigue en el aire"
             , Probe::balls(game).in_use(), std::size_t{ 1 });
   }
}
