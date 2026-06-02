#pragma once

#include "Scene.hpp"
#include "raylib.h"

class GameScene : public Scene {
public:
  GameScene(const std::string &name);
  virtual void OnAttach() override;
  virtual void OnDetach() override;
  virtual void OnUpdate(float delta) override;

  // hacky asf
  entt::entity GetPlayer() { return m_player_id; }
  Texture2D GetBulletTexture() { return m_player_texture; };

private:
  void Rendering();
  void PlayerSpawner();
  void EnemySpawner();
  void StartWave();
  void Input();
  void Movement();
  void Collision();
  void Scripting();
  void KillPlayer();
  void Restart();
  void Wave();

private:
  static constexpr float game_width = 640;
  static constexpr float game_height = 360;
  static constexpr float sprite_size = 32;
  Texture2D m_player_texture;
  Texture2D m_enemy_texture;
  Font m_font;
  entt::entity m_player_id;
  float m_delta = 1.0f / 60.0f;
  uint32_t m_score = 0;
  uint32_t m_xp = 0;
  uint32_t m_health = 100;
  uint32_t m_wave = 0;
  uint32_t m_wave_enemies = 0;
  bool m_in_shop = false;
};