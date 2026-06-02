#pragma once

#include "Components.hpp"
#include "GameScene.hpp"
#include "Scene.hpp"
#include "Script.hpp"
#include "raylib.h"
#include "raymath.h"

class Enemy : public Script {
  static constexpr float speed = 50;

public:
  Enemy(entt::entity entity, Scene *scene) : Script(entity, scene) {}
  virtual void OnAttach() {}
  virtual void OnDetach() {}
  virtual void OnUpdate(float delta) {
    // ugly asf
    auto &reg = m_scene->GetEntities();
    auto player_trans =
        reg.get<Components::Transform>(((GameScene *)m_scene)->GetPlayer());
    auto &t = reg.get<Components::Transform>(m_entity);
    t.velocity = Vector2Scale(
        Vector2Normalize(Vector2Subtract(player_trans.position, t.position)),
        speed);
  }
};