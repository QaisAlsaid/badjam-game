#include "GameLayer.hpp"
#include "App.hpp"
#include "Events.hpp"
#include "raylib.h"
#include "raymath.h"
#include <cmath>
#include <iostream>

void GameLayer::OnAttach() {
  m_event_bus_sub =
      App::Get()->GetEventBus().Subscribe([this](Event *ev) -> bool {
        if (ev->GetEventType() == EventType::SceneSwitched) {
          return OnSceneSwitch(static_cast<SceneSwitchEvent *>(ev));
        }
        return false;
      });
  m_render_texture = LoadRenderTexture(game_width, game_height);
  OnWindowResize(); // initialize m_screen_size
  for (auto &[_, s] : m_background_scenes) {
    s->OnAttach();
  }
  m_main_scene->SetLayer(this);
  m_main_scene->OnAttach();
}

void GameLayer::OnDetach() {
  for (auto &[_, s] : m_background_scenes) {
    s->OnDetach();
  }
  m_main_scene->OnDetach();
  UnloadRenderTexture(m_render_texture);
}

void GameLayer::OnUpdate(float delta) {
  BeginTextureMode(m_render_texture);
  for (auto &[_, s] : m_background_scenes)
    s->OnUpdate(delta);

  m_main_scene->OnUpdate(delta);
  EndTextureMode();
  if (IsWindowResized()) {
    OnWindowResize();
  }
  BeginDrawing();
  ClearBackground(MAGENTA);
  DrawTexturePro(m_render_texture.texture,
                 Rectangle{0, 0, (float)m_render_texture.texture.width,
                           -(float)m_render_texture.texture.height},
                 m_screen_size, Vector2{0, 0}, 0.0f, WHITE);
  EndDrawing();
}

void GameLayer::SetBackgroundScene(const std::string &name,
                                   std::unique_ptr<Scene> scene) {
  m_background_scenes[name] = std::move(scene);
  scene->SetLayer(this);
  scene->OnAttach();
}

bool GameLayer::RemoveBackgroundScene(const std::string &name) {
  if (auto it = m_background_scenes.find(name);
      it != m_background_scenes.end()) {
    it->second->OnDetach();
    m_background_scenes.erase(it);
    return true;
  }
  return false;
}

// this shall not be called when scene is updating (i.e. only queued calls are
// allowed otherwise undefined behavior)
bool GameLayer::OnSceneSwitch(SceneSwitchEvent *ev) {
  m_main_scene->OnDetach();
  m_main_scene = std::move(ev->GetScene());
  m_main_scene->SetLayer(this);
  m_main_scene->OnAttach();
  return true; // it's handled 1- cuz the scene payload is invalidated due to
               // the std::move
               // 2- cuz no one should handle this event other than here
}

void GameLayer::OnWindowResize() {
  float window_width = GetScreenWidth();
  float window_height = GetScreenHeight();

  m_scale = std::fminf(window_width / game_width, window_height / game_height);
  m_screen_size = Rectangle{(window_width - game_width * m_scale) / 2.0f,
                            (window_height - game_height * m_scale) / 2.0f,
                            game_width * m_scale, game_height * m_scale};
}

Vector2 GameLayer::GetVirtualMousePosition() {
  auto mouse = GetMousePosition();
  Vector2 virtual_mouse{0, 0};
  virtual_mouse.x =
      (mouse.x - (GetScreenWidth() - (game_width * m_scale) / 2.0f)) / m_scale;
  virtual_mouse.y =
      (mouse.y - (GetScreenHeight() - (game_height * m_scale) / 2.0f)) /
      m_scale;
  virtual_mouse = Vector2Clamp(virtual_mouse, Vector2{0, 0},
                               Vector2(game_width, game_height));
  return virtual_mouse;
}