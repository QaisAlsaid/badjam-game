#pragma once

#include "Components.hpp"
#include "Scene.hpp"
#include "Script.hpp"
#include "raylib.h"

class QuickScript : public Script {
public:
  QuickScript(
      entt::entity entity, Scene *scene,
      std::function<void(entt::entity entity, Scene *scene)> on_attach = {},
      std::function<void(entt::entity entity, Scene *scene, float)> on_update =
          {},
      std::function<void(entt::entity entity, Scene *scene)> on_detach = {})
      : Script(entity, scene), on_attach(on_attach), on_update(on_update),
        on_detach(on_detach) {}
  virtual void OnAttach() {
    if (on_attach)
      on_attach(m_entity, m_scene);
  }
  virtual void OnDetach() {
    if (on_detach)
      on_detach(m_entity, m_scene);
  }
  virtual void OnUpdate(float delta) {
    if (on_update)
      on_update(m_entity, m_scene, delta);
  }

public:
  std::function<void(entt::entity entity, Scene *scene)> on_attach;
  std::function<void(entt::entity entity, Scene *scene, float)> on_update;
  std::function<void(entt::entity entity, Scene *scene)> on_detach;
};