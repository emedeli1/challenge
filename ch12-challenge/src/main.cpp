// Torneo de luchadores: the game loop with a fixed step.
//
//   ./arena [seed]                the match (default seed: 2026)
//   ./arena --trace TICKS [seed]  no window: simulates TICKS ticks and prints a summary.
//                                 Run it twice with the same seed: you get the same.
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <string_view>
#include <raylib.h>
#include <ai/my_fighter.hpp>
#include <ai/players.hpp>
#include <scn/rules.hpp>
#include <scn/scene_game.hpp>
#include <utils/tracing.hpp>

namespace {

// The fighters of the match: who is blue and who is red. Their trees and their profiles
// (the first two of profiles.txt)
struct Match {
   bool          red_attack{ false };       // key T: red decides always attacking
   bool          red_mine{ false };         // key M: red is your fighter (luchador.txt)
   std::size_t   blue_profile{ 0 };
   std::size_t   red_profile{ 1 };
};

Brain brain_of(TreeTable const& tree, std::size_t profile, std::int32_t level) {
   return { .tree = &tree, .profile = profiles()[profile % profiles().size()]
          , .level = level };
}

// Your fighter: its tree and the first profile of luchador.txt. If the file is wrong,
// it says so and red plays as always
Brain red_of(Match const& m) {
   if (m.red_mine) {
      if (auto const mine{ load_my_profile("luchador.txt") }) {
         return { .tree = &MY_TREE, .profile = *mine, .level = MAX_LEVEL };
      } else {
         std::println(stderr, "{}", mine.error());
      }
   }
   return brain_of(m.red_attack ? ATTACK_TREE : UTILITY_TREE, m.red_profile, MAX_LEVEL);
}

SceneGame new_game(std::uint32_t seed, Match const& m) {
   return SceneGame{ seed, brain_of(UTILITY_TREE, m.blue_profile, MAX_LEVEL), red_of(m) };
}

} // namespace

//-----------------------------------------------------------------------------
// The keys to experiment: they change the selected fighter (never during a system)
//-----------------------------------------------------------------------------
void handle_keys(SceneGame& game, Ui& ui, Match& match) {
   if (IsKeyPressed(KEY_ONE))   { ui.selected = 0; }
   if (IsKeyPressed(KEY_TWO))   { ui.selected = 1; }
   if (IsKeyPressed(KEY_L))     { game.next_level(ui.selected); }

   // - and + (also on the numeric keypad): it thinks slower or faster
   bool const slower{ IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT) };
   bool const faster{ IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD) };
   if (slower)                  { game.think_slower(ui.selected); }
   if (faster)                  { game.think_faster(ui.selected); }

   if (IsKeyPressed(KEY_I))     { game.autopilot(); }
   if (IsKeyPressed(KEY_F))     { ui.whole = !ui.whole; }
   if (IsKeyPressed(KEY_SPACE)) { ui.paused = !ui.paused; }
   if (IsKeyPressed(KEY_N))     { ui.step_once = true; }
   if (IsKeyPressed(KEY_R))     { game = new_game(game.seed() + 1, match); }
   if (IsKeyPressed(KEY_T))     {                  // the same match, red changes its tree
      match.red_attack = !match.red_attack;
      match.red_mine   = false;
      game = new_game(game.seed(), match);
   }
   if (IsKeyPressed(KEY_M))     {                  // the same match, red is your fighter
      match.red_mine = !match.red_mine;
      game = new_game(game.seed(), match);
   }
   if (IsKeyPressed(KEY_P))     {                  // the same match, other style for red
      match.red_profile += 1;
      game = new_game(game.seed(), match);
   }
   if (IsKeyPressed(KEY_O))     {                  // ...and for blue
      match.blue_profile += 1;
      game = new_game(game.seed(), match);
   }
   if (IsKeyPressed(KEY_F11))   { ToggleBorderlessWindowed(); }
   if (IsKeyPressed(KEY_F12))   { TakeScreenshot("luchadores.png"); }
}

//-----------------------------------------------------------------------------
// What the blue fighter (number 1 in the HUD) does this tick: arrows or A and D to walk,
// W, up or Z to jump, J to strike, K to shoot
//-----------------------------------------------------------------------------
Keys read_keys() {
   float dir{};
   if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A)) { dir -= 1.0f; }
   if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) { dir += 1.0f; }
   return {
        .dir    = static_cast<std::int32_t>(dir)
      , .jump   = IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W) || IsKeyPressed(KEY_Z)
      , .strike = IsKeyPressed(KEY_J)
      , .shoot  = IsKeyPressed(KEY_K)
   };
}

//-----------------------------------------------------------------------------
// The window: 1600 x 900, or smaller if the monitor is smaller. It can be resized
//-----------------------------------------------------------------------------
void open_window() {
   SetConfigFlags(FLAG_WINDOW_RESIZABLE);
   InitWindow(1600, 900, "Torneo de luchadores");
   SetWindowMinSize(SCREEN_W / 4, SCREEN_H / 4);

   int const monitor{ GetCurrentMonitor() };
   int const max_w{ GetMonitorWidth(monitor) * 9 / 10 };
   int const max_h{ GetMonitorHeight(monitor) * 9 / 10 };
   if (GetScreenWidth() > max_w || GetScreenHeight() > max_h) {
      int const w{ std::min(max_w, max_h * 16 / 9) };
      SetWindowSize(w, w * 9 / 16);
   }
}

//-----------------------------------------------------------------------------
// The canvas, scaled to fit the window (black bands if its shape is different)
//-----------------------------------------------------------------------------
void draw_scaled(RenderTexture2D const& canvas) {
   auto const  sw{ static_cast<float>(GetScreenWidth()) };
   auto const  sh{ static_cast<float>(GetScreenHeight()) };
   float const w{ static_cast<float>(SCREEN_W) };
   float const h{ static_cast<float>(SCREEN_H) };
   float const k{ std::min(sw / w, sh / h) };

   Rectangle const source{ 0, 0, w, -h };     // render textures are upside down
   Rectangle const target{ (sw - w * k) / 2, (sh - h * k) / 2, w * k, h * k };
   DrawTexturePro(canvas.texture, source, target, { 0, 0 }, 0, WHITE);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void run_game(std::uint32_t const seed) {
   open_window();
   SetTargetFPS(60);  // one frame = one tick of simulation

   // The game draws on the canvas, always at SCREEN_W x SCREEN_H
   RenderTexture2D canvas{ LoadRenderTexture(SCREEN_W, SCREEN_H) };
   SetTextureFilter(canvas.texture, TEXTURE_FILTER_BILINEAR);

   Match     match{};
   SceneGame game{ new_game(seed, match) };
   Ui        ui{};
   while (!WindowShouldClose()) {
      handle_keys(game, ui, match);
      Keys const keys{ read_keys() };

      // The logic advances in whole ticks: never GetFrameTime()
      if ((!ui.paused || ui.step_once) && !game.over()) {
         game.update(keys);
         ui.step_once = false;
      }

      // Render: on the canvas, and the canvas on the window
      BeginTextureMode(canvas);
      game.render(ui);
      EndTextureMode();

      BeginDrawing();
      ClearBackground(BLACK);
      draw_scaled(canvas);
      EndDrawing();
   }
   UnloadRenderTexture(canvas);
   CloseWindow();
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
int main(int argc, char** argv) {
   // Trace a match with a given seed (blue and red: the first two profiles, with the
   // utility tree)
   if (argc >= 3 && std::string_view{ argv[1] } == "--trace") {
      std::uint32_t const seed{ seed_arg(argc, argv, 3) };
      return trace(std::atoi(argv[2]), new_game(seed, Match{}));
   }

   // Run a new match
   run_game(seed_arg(argc, argv, 1));
   return 0;
}
