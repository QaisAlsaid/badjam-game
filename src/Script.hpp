#pragma once

#include <entt/entt.hpp>

class Scene;

class Script {
public:
  Script(entt::entity entity, Scene *scene)
      : m_entity(entity), m_scene(scene) {}
  virtual ~Script() = default;
  virtual void OnAttach() {}
  virtual void OnDetach() {}
  virtual void OnUpdate(float delta) {}

protected:
  entt::entity m_entity;
  Scene *m_scene;
};