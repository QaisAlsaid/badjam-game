#pragma once

#include "Components.hpp"
#include "entt/entt.hpp"

class Layer;

class Scene {
public:
  Scene(const std::string &name) : m_name(name) {}
  virtual ~Scene() = default;
  virtual void OnAttach() {}
  virtual void OnDetach() {}
  virtual void OnUpdate(float delta) {}

  entt::registry &GetEntities() { return m_entities; }
  const entt::registry &GetEntities() const { return m_entities; }

  void SetLayer(Layer *layer) { m_layer = layer; }
  Layer *GetLayer() { return m_layer; }

protected:
  std::string m_name;
  Layer *m_layer;
  entt::registry m_entities;
};