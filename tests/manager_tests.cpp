#include "billi/manager/manager.hpp"
int main() {
  billi::guardian::Manager manager;
  if (manager.id()!=billi::protocol::ManagerId::Guardian) return 1;
  manager.tick(42);
  if (manager.last_tick_ms()!=42) return 2;
  billi::protocol::Message request{},response{};
  request.header.destination=manager.id();
  if (manager.handle(request,response)!=billi::protocol::Status::Ok) return 3;
  return 0;
}
