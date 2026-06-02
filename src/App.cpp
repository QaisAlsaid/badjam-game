#include "App.hpp"
#include "Events.hpp"
#include "Layer.hpp"
#include "Scene.hpp"
#include "raylib.h"
#include <memory>

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.hpp>
#endif

static void UpdateFrame();

App *App::s_app = nullptr;

App::App(std::unique_ptr<Layer> l) {
  m_layers.push_back(std::move(l));
  s_app = this;
  InitAudioDevice();
}

App::~App() {
  CloseAudioDevice();
  s_app = nullptr;
}

App *App::Get() { return s_app; }

void App::Run() {
  InitWindow(640, 360, "Game");
  SetWindowState(FLAG_WINDOW_RESIZABLE);
  for (const auto &l : m_layers) {
    l->OnAttach();
  }
#if defined(PLATFORM_WEB)
  emscripten_set_main_loop(UpdateFrame, 0, 1);
#else
  SetTargetFPS(60);
  while (!WindowShouldClose()) {
    UpdateFrame();
  }
#endif
  for (const auto &l : m_layers) {
    l->OnDetach();
  }
}

void App::Update() {
  m_events.Update();
  auto delta = GetFrameTime();
  // update background scenes before main so main takes over the render
  for (const auto &l : m_layers) {
    l->OnUpdate(delta);
  }
}

void UpdateFrame() { App::Get()->Update(); }

DefaultEventBus &App::GetEventBus() { return m_events; }