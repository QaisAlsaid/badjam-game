#include "UUID.hpp"

#include <random>

static std::random_device s_rd;
static std::mt19937_64 s_engine;
static std::uniform_int_distribution<uint64_t> s_ud;

UUID::UUID() { m_id = gen(); }

UUID::UUID(uint64_t id) : m_id(id) {}

uint64_t UUID::gen() { return s_ud(s_engine); }