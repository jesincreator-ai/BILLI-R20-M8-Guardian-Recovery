#include "billi/manager/manager.hpp"
#include <cassert>
int main(){billi::guardian::Manager m;assert(m.id()==billi::protocol::ManagerId::Guardian);m.tick(42);assert(m.last_tick_ms()==42);billi::protocol::Message a{},b{};a.header.destination=m.id();assert(m.handle(a,b)==billi::protocol::Status::Ok);}
