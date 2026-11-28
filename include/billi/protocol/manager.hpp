#pragma once
#include "billi/protocol/message.hpp"
namespace billi::protocol { class IManager{public:virtual ~IManager()=default;virtual ManagerId id()const noexcept=0;virtual Status handle(const Message&,Message&)noexcept=0;virtual void tick(std::uint32_t)noexcept=0;};}
