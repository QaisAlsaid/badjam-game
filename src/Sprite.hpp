#pragma once

#include "raylib.h"
#include <vector>

class Sprite {
public:
  Sprite(Texture2D tex, Rectangle uv_coords)
      : m_texture(tex), m_uv_coords(uv_coords) {}

  void SetUVCoords(Rectangle uv_coords) { m_uv_coords = uv_coords; }
  void SetTexture(Texture2D tex) { m_texture = tex; }

  Texture2D GetTexture() { return m_texture; }
  Rectangle GetSource() {
    return {0, 0, (float)m_texture.width, (float)m_texture.height};
  }
  Rectangle GetDest() { return m_uv_coords; }

private:
  Texture2D m_texture;
  Rectangle m_uv_coords;
};

class AnimatedSprite {
public:
private:
};