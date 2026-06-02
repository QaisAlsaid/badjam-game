#pragma once
#include "Scene.hpp"
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <type_traits>
#include <vector>

template <typename EventType, typename Fun>
  requires std::is_invocable_r_v<bool, Fun, EventType *>
class EventBus {
public:
  // the bus should always outlive the subscription
  class Subscription {
  public:
    Subscription() = default;
    Subscription(EventBus *bus, size_t index) : bus(bus), index(index) {}
    ~Subscription() {
      if (bus)
        bus->Unsubscribe({index});
    }

  private:
    EventBus *bus;
    size_t index;
  };

  struct UnsubscriptionOrder {
    size_t index;
    // maybe later add requester and such for now just number will do
  };

public:
  explicit EventBus(bool allow_blocking = true) {}
  ~EventBus() = default;
  EventBus(const EventBus &) = delete;
  EventBus(EventBus &&) = delete;

  Subscription Subscribe(Fun &&callback) {
    m_subscribers.push_back(callback);
    return Subscription{this, (size_t)m_subscribers.size() - 1};
  }

  void Send(EventType &&e) {
    for (const auto &callback : m_subscribers) {
      if (!e.IsHandled() && static_cast<bool>(callback(&e))) {
        e.SetHandled();
        return;
      }
    }
  }

  void Send(EventType &&e) const {
    for (const auto &callback : m_subscribers) {
      if (!e.IsHandled() && static_cast<bool>(callback(&e))) {
        e.SetHandled();
        return;
      }
    }
  }

  void Queue(EventType &&e) const { m_events.push_back(e); }

  void Update() {
    for (auto &uo : m_to_unsubscribe) {
      if (uo.index < m_subscribers.size()) {
        m_subscribers.erase(m_subscribers.begin() + uo.index);
      } else {
        // error
      }
    }

    for (auto &event : m_events) {
      for (const auto &subscriber : m_subscribers) {
        if (!event.IsHandled() && static_cast<bool>(subscriber(&event))) {
          event.SetHandled();
          break;
        }
      }
    }
    m_events.clear();
  }

private:
  void Unsubscribe(UnsubscriptionOrder uo) { m_to_unsubscribe.push_back(uo); }

private:
  std::vector<UnsubscriptionOrder> m_to_unsubscribe;
  std::vector<Fun> m_subscribers;
  std::deque<EventType> m_events;
};

enum class EventType {
  SceneSwitched,
};

class Event {
public:
  virtual EventType GetEventType() const = 0;
  virtual std::string GetName() const = 0;

  inline bool IsHandled() const { return m_handled; }
  inline void SetHandled() { m_handled = true; }

private:
  bool m_handled = false;
};

class SceneSwitchEvent : public Event {
public:
  SceneSwitchEvent(std::unique_ptr<Scene> scene) : m_scene(std::move(scene)) {}

  std::unique_ptr<Scene> &GetScene() { return m_scene; }
  EventType GetEventType() const override { return EventType::SceneSwitched; }
  std::string GetName() const override { return "SceneSwitch"; }

private:
  std::unique_ptr<Scene> m_scene;
};

using DefaultEventBus = EventBus<Event, std::function<bool(Event *)>>;