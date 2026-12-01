// Pruebas del ejercicio 9: el pool de bolas, que da siempre el último hueco libre
#include <ejercicios/pruebas/prueba.hpp>

namespace {

Ball ball(float x) {
   return { .pos = { x, 0.0f }, .vel = { 1.0f, 0.0f }, .team = 1, .ticks = 50 };
}

bool holds(BallPool& pool, std::size_t i) { return Probe::slot(pool, i).has_value(); }

Vec2 pos_at(BallPool& pool, std::size_t i) {
   return holds(pool, i) ? Probe::slot(pool, i)->pos : Vec2{ -1.0f, -1.0f };
}

} // namespace

int main() {
   Prueba t{ "Ejercicio 9: el pool de bolas" };

   t.p(1, "lo normal");
   {
      BallPool pool;
      Ball* a{ pool.alloc(ball(10.0f)) };
      t.expect("alloc da un puntero a la bola nueva", a != nullptr, true);
      t.expect("... que está en el último hueco (31), no en el primero (lo nuevo)"
             , holds(pool, MAX_BALLS - 1) && !holds(pool, 0), true);
      t.expect("... con los datos de la bola que se le pasa", pos_at(pool, MAX_BALLS - 1)
             , Vec2{ 10.0f, 0.0f });
      t.expect("... y el puntero apunta a esa bola, dentro del hueco"
             , holds(pool, MAX_BALLS - 1) && a == &*Probe::slot(pool, MAX_BALLS - 1)
             , true);
      (void)pool.alloc(ball(20.0f));
      t.expect("la segunda bola, en el hueco 30", holds(pool, MAX_BALLS - 2), true);
      t.expect("in_use cuenta las bolas en el aire", pool.in_use(), std::size_t{ 2 });
      pool.release(MAX_BALLS - 1);
      t.expect("release deja libre el hueco 31", holds(pool, MAX_BALLS - 1), false);
      t.expect("... y no toca el 30", holds(pool, MAX_BALLS - 2), true);
      t.expect("... in_use cuenta 1", pool.in_use(), std::size_t{ 1 });
      (void)pool.alloc(ball(30.0f));
      t.expect("la siguiente bola reutiliza el hueco 31, el último libre"
             , pos_at(pool, MAX_BALLS - 1), Vec2{ 30.0f, 0.0f });
   }

   t.p(2, "los límites");
   {
      BallPool pool;
      int given{};
      for (std::size_t i{}; i < MAX_BALLS; i += 1) {
         given += pool.alloc(ball(static_cast<float>(i))) != nullptr;
      }
      t.expect("caben MAX_BALLS (32) bolas", given, 32);
      t.expect("... la primera quedó en el hueco 31 y la última en el 0"
             , pos_at(pool, MAX_BALLS - 1).x() + pos_at(pool, 0).x(), 31.0f);
      t.expect("... y in_use las cuenta", pool.in_use(), MAX_BALLS);
      t.expect("la bola 33 no cabe: alloc da nullptr", pool.alloc(ball(99.0f)) == nullptr
             , true);
      t.expect("... y no cambia nada", pool.in_use(), MAX_BALLS);
      pool.release(5);
      (void)pool.alloc(ball(99.0f));
      t.expect("liberado el hueco 5, la nueva bola va ahí (el único libre)"
             , pos_at(pool, 5), Vec2{ 99.0f, 0.0f });
      pool.release(0);
      pool.release(17);
      (void)pool.alloc(ball(77.0f));
      t.expect("con el 0 y el 17 libres, va al 17: el último libre"
             , pos_at(pool, 17), Vec2{ 77.0f, 0.0f });
      t.expect("... y el 0 sigue libre", holds(pool, 0), false);
   }
   {
      BallPool pool;
      t.expect("un pool vacío: 0 bolas", pool.in_use(), std::size_t{ 0 });
      pool.release(5);
      t.expect("liberar un hueco libre no hace daño", pool.in_use(), std::size_t{ 0 });
   }
}
