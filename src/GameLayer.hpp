#pragma once

#include "Events.hpp"
#include "Layer.hpp"
#include "Scene.hpp"
#include "raylib.h"
#include <memory>
#include <string>
#include <unordered_map>

class GameLayer : public Layer {
public:
  GameLayer(const std::string &name, std::unique_ptr<Scene> main_scene)
      : Layer(name), m_main_scene(std::move(main_scene)) {}
  void OnAttach() override;
  void OnDetach() override;
  void OnUpdate(float delta) override;

  void SwitchScene(std::unique_ptr<Scene> new_scene);
  void SetBackgroundScene(const std::string &name,
                          std::unique_ptr<Scene> scene);
  bool RemoveBackgroundScene(const std::string &name);
  Vector2 GetVirtualMousePosition();

private:
  bool OnSceneSwitch(SceneSwitchEvent *e);
  void OnWindowResize();

private:
  static constexpr float game_width = 640;
  static constexpr float game_height = 360;
  DefaultEventBus::Subscription m_event_bus_sub;
  std::unique_ptr<Scene> m_main_scene = nullptr;
  std::unordered_map<std::string, std::unique_ptr<Scene>> m_background_scenes;
  RenderTexture2D m_render_texture;
  Rectangle m_screen_size;
  float m_scale = 1.0f;
};