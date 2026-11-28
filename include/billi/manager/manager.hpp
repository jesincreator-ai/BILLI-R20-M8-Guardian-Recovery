#pragma once
#include "billi/protocol/manager.hpp"
namespace billi::guardian{class Manager final:public protocol::IManager{public:protocol::ManagerId id()const noexcept override;protocol::Status handle(const protocol::Message&,protocol::Message&)noexcept override;void tick(std::uint32_t)noexcept override;std::uint32_t last_tick_ms()const noexcept{return tick_;}const char* capability()const noexcept;private:std::uint32_t tick_{0};};}
