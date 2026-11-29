#include "billi/manager/manager.hpp"

namespace billi::guardian {

protocol::ManagerId Manager::id() const noexcept { return protocol::ManagerId::Guardian; }

const char* Manager::capability() const noexcept {
  return "Fail-closed motion authorization with emergency-stop priority";
}

void Manager::tick(std::uint32_t now_ms) noexcept { tick_ = now_ms; }

bool Manager::authorize_forward(const MotionSafetyInput& input) const noexcept {
  return !input.emergency_stop && input.sensor_valid && input.sensor_fresh && input.obstacle_clear;
}

bool Manager::authorize_turn_or_reverse(const MotionSafetyInput& input) const noexcept {
  return !input.emergency_stop && input.sensor_valid && input.sensor_fresh;
}

protocol::Status Manager::handle(const protocol::Message& in, protocol::Message& out) noexcept {
  if (!protocol::valid_message(in) || in.header.destination != id()) return protocol::Status::Invalid;
  out = in;
  out.header.source = id();
  out.header.destination = in.header.source;
  out.header.type = protocol::MessageType::Response;
  if (in.header.priority == protocol::Priority::Emergency) return protocol::Status::Ok;
  return protocol::Status::Ok;
}

}  // namespace billi::guardian
