#pragma once

#include <cstdint>
#include <vector>

class UUID {
public:
  UUID();
  UUID(uint64_t);
  UUID(const UUID &) = default;

  operator uint64_t() const { return m_id; }

public:
private:
  uint64_t gen();

private:
  uint64_t m_id;
};

namespace std {
template <> struct hash<UUID> {
  size_t operator()(const UUID &uuid) const {
    return hash<uint64_t>()(static_cast<uint64_t>(uuid));
  }
};
} // namespace std