#pragma once

#include "Components.hpp"
#include "raylib.h"
#include <functional>

Vector2 AABBCollision(Rectangle a, Rectangle b);
void ResolveCollision(
    Components::Transform &a_trans, Components::HitBox a_hb,
    Components::Transform &b_trans, const Components::HitBox b_hb,
    std::function<void(Vector2 overlap, Vector2 prev_overlap)> cb);