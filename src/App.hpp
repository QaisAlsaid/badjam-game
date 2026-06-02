#pragma once

#include "Events.hpp"
#include "Layer.hpp"
#include "Scene.hpp"
#include <memory>
#include <unordered_map>

class App {
public:
  App(std::unique_ptr<Layer> starting_layer);
  ~App();

  void Run();
  void Update();

  DefaultEventBus &GetEventBus();
  static App *Get();

private:
  DefaultEventBus m_events;
  std::vector<std::unique_ptr<Layer>> m_layers;
  static App *s_app;
};