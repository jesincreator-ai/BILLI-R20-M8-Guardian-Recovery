#include "billi/manager/manager.hpp"

int main() {
  using billi::guardian::Manager;
  using billi::guardian::MotionSafetyInput;
  using billi::protocol::Message;
  using billi::protocol::Status;

  Manager manager;
  if (manager.id() != billi::protocol::ManagerId::Guardian) return 1;
  manager.tick(42U);
  if (manager.last_tick_ms() != 42U) return 2;

  Message request{}, response{};
  request.header.destination = manager.id();
  if (manager.handle(request, response) != Status::Ok) return 3;
  request.header.destination = billi::protocol::ManagerId::Language;
  if (manager.handle(request, response) != Status::Invalid) return 4;
  request.header.destination = manager.id();
  request.header.payload_size = static_cast<std::uint16_t>(billi::protocol::kMaxPayloadBytes + 1U);
  if (manager.handle(request, response) != Status::Invalid) return 5;

  MotionSafetyInput input{false, true, true, true};
  if (!manager.authorize_forward(input)) return 6;
  if (!manager.authorize_turn_or_reverse(input)) return 7;
  input.obstacle_clear = false;
  if (manager.authorize_forward(input)) return 8;
  if (!manager.authorize_turn_or_reverse(input)) return 9;
  input.sensor_fresh = false;
  if (manager.authorize_forward(input)) return 10;
  if (manager.authorize_turn_or_reverse(input)) return 11;
  input.sensor_fresh = true;
  input.sensor_valid = false;
  if (manager.authorize_forward(input)) return 12;
  if (manager.authorize_turn_or_reverse(input)) return 13;
  input.sensor_valid = true;
  input.emergency_stop = true;
  if (manager.authorize_forward(input)) return 14;
  if (manager.authorize_turn_or_reverse(input)) return 15;

  request.header.priority = billi::protocol::Priority::Emergency;
  request.header.payload_size = 0;
  if (manager.handle(request, response) != Status::Ok) return 16;
  return 0;
}
