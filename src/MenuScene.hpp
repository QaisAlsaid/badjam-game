#pragma once

#include "Scene.hpp"
#include "raylib.h"

class MenuScene : public Scene {
public:
  void OnUpdate(float delta) override {
    ClearBackground(RAYWHITE);
    DrawText("Yes it's working", 320, 180, 18, BLACK);
  }
};