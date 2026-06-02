#pragma once

#include "Script.hpp"
#include "UUID.hpp"
#include "raylib.h"
#include <functional>
#include <string>
#include <unordered_map>

namespace Components {
struct ID {
  ID() = default;
  ID(UUID id) : id(id) {}

  UUID id;
};

struct Tag {
  Tag() = default;
  Tag(const std::string &tag) : tag(tag) {}
  std::string tag;
};

struct NativeScript {
  NativeScript() = default;
  NativeScript(Script *instance) : instance(instance) {}

  ~NativeScript() {
    if (instance) {
      delete instance;
      instance = nullptr;
    }
  }

  Script *instance = nullptr;
};

struct Transform {
  Transform() = default;
  Transform(const Vector2 &pos, const Vector2 &velocity = Vector2{0, 0},
            float rotation = 0.0f)
      : position(pos), rotation(rotation) {}

  Vector2 position{0.0f, 0.0f};
  Vector2 previous_position{0.0f, 0.0f};
  Vector2 velocity{0.0f, 0.0f};
  float rotation{0.0f};
};

struct SpriteRenderer {
  SpriteRenderer() = default;
  SpriteRenderer(Texture2D tex, Rectangle coords, Color color,
                 const Vector2 &origin = {0, 0}, uint32_t z_index = 0)
      : texture(tex), coords(coords), color(color), origin(origin),
        z_index(z_index) {}
  Texture2D texture;
  Rectangle coords;
  Color color;
  Vector2 origin;
  uint32_t z_index = 0;
};

struct TextRenderer {
  TextRenderer() = default;
  TextRenderer(const std::string &text, Color color, uint32_t size = 16)
      : text(text), color(color), size(size) {}
  std::string text;
  Color color;
  uint32_t size;
};

struct AnimatedSpriteRenderer {
  struct Animation {
    struct Frame {
      Rectangle coords;
      float time{0.0f};
    };
    std::vector<Frame> frames;
    Texture2D texture;
    uint32_t m_current_frame;
    bool is_cycle = true;
    ;
  };

  std::unordered_map<std::string, Animation> animations;
  std::string m_current_animation;
  uint32_t z_index;
};

struct Lifespan {
  Lifespan() = default;
  Lifespan(float lifespan) : lifespan(lifespan), remaining(lifespan) {}

  float lifespan, remaining;
};

struct HitBox {
  HitBox() = default;
  HitBox(const Vector2 &pos, const Vector2 &size) : position(pos), size(size) {}

  Vector2 position;
  Vector2 size;
};

struct Score {
  Score() = default;
  Score(int score) : score(score) {}
  int score;
};

struct Damage {
  Damage() = default;
  Damage(int damage) : damage(damage) {}

  int damage;
};

struct Health {
  Health() = default;
  Health(int health) : health(health) {}

  int health;
};

struct DeltaTimer {
  struct Specs {
    float time{0.0f};
    bool is_one_shot{false};
    bool is_started{true};
    std::function<void(float elapsed_time)> on_timeout;
  };

  DeltaTimer() = default;
  DeltaTimer(const Specs &specs) : specs(specs), settime(specs.time) {}

  Specs specs;
  float settime{0.0f};
};

} // namespace Components