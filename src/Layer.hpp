#pragma once

#include <string>
class Layer {
public:
  Layer(const std::string &name) : m_name(name) {};
  virtual ~Layer() {};

  virtual void OnAttach() {}
  virtual void OnDetach() {}
  virtual void OnUpdate(float delta) {}

  inline void SetName(const std::string &name) { m_name = name; }
  inline const std::string &GetName() const { return m_name; }
  inline void SetActive(bool active) { m_active = active; }
  inline bool IsActive() { return m_active; }

private:
  std::string m_name;
  bool m_active = true;
};