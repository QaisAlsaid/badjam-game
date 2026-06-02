#include "GameScene.hpp"
#include "Components.hpp"
#include "Enemy.hpp"
#include "Physics.hpp"
#include "Player.hpp"
#include "QuickScript.hpp"
#include "Script.hpp"
#include "raylib.h"
#include "raymath.h"
#include <iostream>
#include <string>

GameScene::GameScene(const std::string &name) : Scene(name) {}

void GameScene::OnAttach() {
  m_player_texture = LoadTexture("test_image.png");
  m_enemy_texture = m_player_texture;
  if (!IsTextureValid(m_player_texture)) {
    std::cerr << "failed to load tex!\n";
    return;
  }

  PlayerSpawner();
  EnemySpawner();

  auto &reg = GetEntities();

  auto e = reg.create();
  reg.emplace<Components::Transform>(e, Vector2{0.0f, 0.0f});
  reg.emplace<Components::TextRenderer>(e, "0", BLACK, 32);
  auto qs = new QuickScript{e, this};
  qs->on_update = [this, &reg](entt::entity e, Scene *, float) {
    auto &t = reg.get<Components::Transform>(e);
    auto text = "Health: " + std::to_string(m_health);
    auto &tr = reg.get<Components::TextRenderer>(e);
    tr.text = text;
    t.position = {(float)MeasureText(text.c_str(), tr.size), 0.0f};
  };
  reg.emplace<Components::NativeScript>(e, qs);

  auto view = reg.view<Components::NativeScript>();
  for (auto e : view) {
    auto &ns = view.get<Components::NativeScript>(e);
    ns.instance->OnAttach();
  }
}

void GameScene::OnDetach() {
  auto &reg = GetEntities();
  auto view = reg.view<Components::NativeScript>();
  for (auto e : view) {
    auto &ns = view.get<Components::NativeScript>(e);
    ns.instance->OnDetach();
  }
}

void GameScene::OnUpdate(float delta) {
  m_delta = delta;
  ClearBackground(RAYWHITE);
  Wave();
  Scripting();
  Movement();
  Collision();
  Rendering();
}

void GameScene::Wave() {
  if (m_in_shop)
    return;

  auto &reg = GetEntities();
  if (m_wave_enemies == 0) {
    auto ticker = reg.create();
    Components::DeltaTimer::Specs specs;
    specs.time = 1.0f;
    uint32_t ticker_time = 3;
    specs.on_timeout = [this, ticker, &ticker_time](float) {
      if (ticker_time-- == 0) {
        GetEntities().destroy(ticker);
        StartWave();
      } else {
        auto &text = GetEntities().get<Components::TextRenderer>(ticker);
        text.text = "New Wave In: " + std::to_string(ticker_time);
      }
    };
    reg.emplace<Components::DeltaTimer>(ticker, specs);
    reg.emplace<Components::Transform>(
        ticker, Vector2{game_width / 2.0f, game_height / 2.0f});
    reg.emplace<Components::TextRenderer>(ticker, std::to_string(ticker_time),
                                          BLACK);
  }
}

void GameScene::Scripting() {
  auto &reg = GetEntities();
  auto view = reg.view<Components::NativeScript>();
  for (auto e : view) {
    auto &ns = view.get<Components::NativeScript>(e);
    ns.instance->OnUpdate(m_delta);
  }
}

void GameScene::Rendering() {
  auto &reg = GetEntities();
  auto sprite_view =
      reg.view<Components::Transform, Components::SpriteRenderer>();
  for (auto e : sprite_view) {
    const auto &[t, s] =
        sprite_view.get<Components::Transform, Components::SpriteRenderer>(e);
    const auto dest =
        Rectangle{t.position.x, t.position.y, s.coords.width, s.coords.height};
    DrawTexturePro(s.texture, s.coords, dest, s.origin, t.rotation, s.color);
  }

  auto hb_view = reg.view<Components::Transform, Components::HitBox>();
  for (auto e : hb_view) {
    const auto &[t, hb] =
        hb_view.get<Components::Transform, Components::HitBox>(e);
    auto pos = Vector2Add(t.position, hb.position);
    DrawRectanglePro(Rectangle{pos.x, pos.y, hb.size.x, hb.size.y},
                     Vector2Scale(hb.size, 0.5f), 0.0f, ColorAlpha(BLUE, 0.5f));
  }

  auto text_view = reg.view<Components::Transform, Components::TextRenderer>();
  for (auto e : text_view) {
    auto &&[t, tr] =
        text_view.get<Components::Transform, Components::TextRenderer>(e);
    std::cout << "drawing text: pos: [" << t.position.x << ", " << t.position.y
              << "] text: " << tr.text << "\n";

    auto sz = MeasureText(tr.text.c_str(), tr.size);
    DrawText(tr.text.c_str(), t.position.x - sz, t.position.y, tr.size,
             tr.color);
  }
}

void GameScene::Movement() {
  auto &reg = GetEntities();
  auto view = reg.view<Components::Transform>();
  for (auto e : view) {
    auto &t = view.get<Components::Transform>(e);
    t.previous_position = t.position;
    t.position = Vector2Add(t.position, Vector2Scale(t.velocity, m_delta));
  }
}

void GameScene::PlayerSpawner() {
  auto &reg = GetEntities();
  m_player_id = reg.create();
  reg.emplace<Components::ID>(m_player_id);
  reg.emplace<Components::Tag>(m_player_id, "Player");
  reg.emplace<Components::NativeScript>(
      m_player_id, static_cast<Script *>(new Player(m_player_id, this)));
  reg.emplace<Components::Transform>(m_player_id, Vector2{200, 200},
                                     Vector2Zero(), 0);
  reg.emplace<Components::SpriteRenderer>(m_player_id, m_player_texture,
                                          Rectangle{0, 0, 32.0f, 32.0f}, WHITE,
                                          Vector2{16, 16});
  reg.emplace<Components::HitBox>(m_player_id, Vector2{0, 0}, Vector2{32, 32});
}

void GameScene::Collision() {
  auto &reg = GetEntities();
  auto &&[pt, phb] =
      reg.get<Components::Transform, Components::HitBox>(m_player_id);
  auto hb_pos = Vector2Add(pt.position, phb.position);
  if (hb_pos.x + phb.size.x / 2.0f >= game_width) {
    pt.position.x = game_width - phb.size.x / 2.0f;
  } else if (hb_pos.x - phb.size.x / 2.0f <= 0) {
    pt.position.x = phb.size.x / 2.0f;
  }
  if (hb_pos.y + phb.size.y / 2.0f >= game_height) {
    pt.position.y = game_height - phb.size.y / 2.0f;
  } else if (hb_pos.y - phb.size.y / 2.0f <= 0) {
    pt.position.y = phb.size.y / 2.0f;
  }

  auto hb_view =
      reg.view<Components::Transform, Components::HitBox, Components::Damage>();
  for (auto e : hb_view) {
    auto &&[t, hb, d] = hb_view.get<Components::Transform, Components::HitBox,
                                    Components::Damage>(e);
    ResolveCollision(pt, phb, t, hb, [this, d](auto, auto) {
      m_health -= d.damage;
      if (m_health < 0) {
        KillPlayer();
      }
    });
  }

  auto bull_view = reg.view<Components::Tag, Components::Transform,
                            Components::HitBox, Components::Damage>();
  for (auto e : bull_view) {
    auto en_view = reg.view<Components::Tag, Components::Transform,
                            Components::HitBox, Components::Health>();
    auto &&[b_tag, b_trans, b_hb, b_d] =
        bull_view.get<Components::Tag, Components::Transform,
                      Components::HitBox, Components::Damage>(e);
    if (b_tag.tag != "Bullet") // i hate it but dont have anytime fuckkk
      continue;
    for (auto ee : en_view) {
      auto &&[e_tag, e_trans, e_hb, e_health] =
          en_view.get<Components::Tag, Components::Transform,
                      Components::HitBox, Components::Health>(ee);
      if (e_tag.tag != "Enemy")
        continue;

      ResolveCollision(b_trans, b_hb, e_trans, e_hb,
                       [&reg, &b_d, &e_health, e, ee](auto, auto) {
                         e_health.health -= b_d.damage;
                         if (e_health.health <= 0) {
                           reg.destroy(ee);
                         }
                         reg.destroy(e);
                       });
    }
  }
}

void GameScene::KillPlayer() {
  auto &reg = GetEntities();
  auto &s = reg.get<Components::NativeScript>(m_player_id);
  s.instance->OnDetach();

  auto v = reg.view<Components::NativeScript>();
  for (auto e : v) {
    auto &ns = v.get<Components::NativeScript>(e);
    ns.instance->OnDetach();
  }

  reg.clear();

  {
    auto timer = reg.create();
    Components::DeltaTimer::Specs specs;
    specs.time = 3.0f;
    specs.on_timeout = [this, timer](float) {
      GetEntities().destroy(timer);
      Restart();
    };
    reg.emplace<Components::DeltaTimer>(timer, specs);
  }
  {
    auto ticker = reg.create();
    Components::DeltaTimer::Specs specs;
    specs.time = 1.0f;
    uint32_t ticker_time = 3;
    specs.on_timeout = [this, ticker, &ticker_time](float) {
      if (ticker_time-- == 0) {
        GetEntities().destroy(ticker);
      } else {
        auto &text = GetEntities().get<Components::TextRenderer>(ticker);
        text.text = std::to_string(ticker_time);
      }
    };
    reg.emplace<Components::DeltaTimer>(ticker, specs);
    reg.emplace<Components::Transform>(
        ticker, Vector2{game_width / 2.0f, game_height / 2.0f});
    reg.emplace<Components::TextRenderer>(ticker, std::to_string(ticker_time),
                                          BLACK);
  }
}

void GameScene::Restart() {}

void GameScene::EnemySpawner() {
  auto &reg = GetEntities();
  auto e = reg.create();
  reg.emplace<Components::ID>(e);
  reg.emplace<Components::Tag>(e, "Player");
  reg.emplace<Components::NativeScript>(
      e, static_cast<Script *>(new Enemy(e, this)));
  Vector2 rand{0.0f, 0.0f};
  auto rand_choice = GetRandomValue(0, 1);
  if (rand_choice)
    rand.x = GetRandomValue(0, 640);
  else
    rand.y = GetRandomValue(0, 360);
  reg.emplace<Components::Transform>(e, rand, Vector2Zero(), 0);
  reg.emplace<Components::SpriteRenderer>(e, m_enemy_texture,
                                          Rectangle{0, 0, 32.0f, 32.0f}, GREEN,
                                          Vector2{16, 16});
  reg.emplace<Components::HitBox>(e, Vector2{0, 0}, Vector2{32, 32});
  reg.emplace<Components::Damage>(e, 1);
}

void GameScene::StartWave() {
  m_wave++;
  m_wave_enemies = std::min(m_wave * 5, 100u);
  for (uint32_t i = 0; i < m_wave_enemies; ++i) {
    EnemySpawner();
  }
}