#include "Physics.hpp"
#include "raylib.h"
#include "raymath.h"
#include <cstdlib>
#include <functional>

Vector2 AABBCollision(Rectangle a, Rectangle b) {
  const auto delta = Vector2{abs(a.x - b.x), abs(a.y - b.y)};
  Vector2 sum_size{a.width / 2.0f + b.width / 2.0f,
                   a.height / 2.0f + b.height / 2.0f};
  const auto dif = Vector2Subtract(sum_size, delta);
  return dif;
}

void ResolveCollision(
    Components::Transform &a_trans, const Components::HitBox a_hb,
    Components::Transform &b_trans, const Components::HitBox b_hb,
    std::function<void(Vector2 overlap, Vector2 prev_overlap)> cb) {
  auto overlap = AABBCollision(Rectangle{a_trans.position.x, a_trans.position.y,
                                         a_hb.size.x, a_hb.size.y},
                               Rectangle{b_trans.position.x, b_trans.position.y,
                                         b_hb.size.x, b_hb.size.y});

  if (overlap.x > 0.0f && overlap.y > 0.0f) // collision
  {
    const auto prev_overlap = AABBCollision(
        Rectangle{a_trans.previous_position.x, a_trans.previous_position.y,
                  a_hb.size.x, a_hb.size.y},
        Rectangle{b_trans.previous_position.x, b_trans.previous_position.y,
                  b_hb.size.x, b_hb.size.y});
    cb(overlap, prev_overlap);
    if (prev_overlap.y > 0) {
      overlap.x *= 1.2;
      if (a_trans.position.y > b_trans.position.y) {
        a_trans.position.y += overlap.x / 2.0f;
        b_trans.position.y -= overlap.x / 2.0f;
      } else {
        a_trans.position.y -= overlap.x / 2.0f;
        b_trans.position.y += overlap.x / 2.0f;
      }
    }
    if (prev_overlap.x > 0) {
      overlap.y *= 1.2;
      if (a_trans.position.x > b_trans.position.x) {
        a_trans.position.x += overlap.y / 2.0f;
        b_trans.position.x -= overlap.y / 2.0f;
      } else {
        a_trans.position.x -= overlap.y / 2.0f;
        b_trans.position.x += overlap.y / 2.0f;
      }
    }
  }
}