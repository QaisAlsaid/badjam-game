#include "App.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include <memory>

int main() {
  std::unique_ptr<GameLayer> game_layer(new GameLayer(
      "Game", std::move(std::make_unique<GameScene>("game_scene"))));
  App app(std::move(game_layer));
  app.Run();
}