#pragma once
#include <cstdint>
#include "billi/protocol/manager.hpp"

namespace billi::guardian {

struct MotionSafetyInput {
  bool emergency_stop{false};
  bool sensor_valid{false};
  bool sensor_fresh{false};
  bool obstacle_clear{false};
};

class Manager final : public protocol::IManager {
 public:
  protocol::ManagerId id() const noexcept override;
  protocol::Status handle(const protocol::Message&, protocol::Message&) noexcept override;
  void tick(std::uint32_t) noexcept override;
  std::uint32_t last_tick_ms() const noexcept { return tick_; }
  const char* capability() const noexcept;
  bool authorize_forward(const MotionSafetyInput& input) const noexcept;
  bool authorize_turn_or_reverse(const MotionSafetyInput& input) const noexcept;
 private:
  std::uint32_t tick_{0};
};

}  // namespace billi::guardian
