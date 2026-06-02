#pragma once

#include "Components.hpp"
#include "GameLayer.hpp"
#include "GameScene.hpp"
#include "Scene.hpp"
#include "Script.hpp"
#include "raylib.h"

class Player : public Script {
  static constexpr float speed = 100.0f;

public:
  Player(entt::entity entity, Scene *scene) : Script(entity, scene) {}
  virtual void OnAttach() {}
  virtual void OnDetach() {}
  virtual void OnUpdate(float delta) {
    auto gl = (GameLayer *)m_scene->GetLayer();
    auto gs = (GameScene *)m_scene;
    auto &reg = m_scene->GetEntities();
    auto &t = reg.get<Components::Transform>(m_entity);
    t.velocity = Vector2{0.0f, 0.0f};
    if (IsKeyDown(KEY_W)) {
      t.velocity.y = -speed;
    }
    if (IsKeyDown(KEY_S)) {
      t.velocity.y = speed;
    }
    if (IsKeyDown(KEY_D)) {
      t.velocity.x = speed;
    }
    if (IsKeyDown(KEY_A)) {
      t.velocity.x = -speed;
    }
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
      auto mp = gl->GetVirtualMousePosition();
      auto bullet = reg.create();
      auto &damage = reg.emplace<Components::Damage>(bullet, 1);
      auto &hb = reg.emplace<Components::HitBox>(bullet);
      auto &t = reg.emplace<Components::Transform>(bullet);
      // auto &tr = reg.emplace<Components::SpriteRenderer>(
      //     bullet, gs->GetBulletTexture());
    }
  }
};