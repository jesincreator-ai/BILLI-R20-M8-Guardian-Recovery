#pragma once
#include <array>
#include <cstdint>
namespace billi::protocol {
inline constexpr std::uint16_t kProtocolMajor=1,kProtocolMinor=0;inline constexpr std::size_t kMaxPayloadBytes=192;
enum class ManagerId:std::uint8_t{Chief=1,Language=2,Knowledge=3,Vision=4,Motion=5,Controller=6,Navigation=7,Guardian=8};
enum class MessageType:std::uint8_t{Register=1,Request=2,Response=3,Event=4,Heartbeat=5,SafetyVeto=6,Fault=7,Cancel=8};
enum class Priority:std::uint8_t{Low=0,Normal=1,High=2,Emergency=3};
enum class Status:std::uint8_t{Ok=0,Rejected=1,Busy=2,Timeout=3,Invalid=4,Unsupported=5,Fault=6};
struct MessageHeader{std::uint16_t major{kProtocolMajor},minor{kProtocolMinor};std::uint32_t message_id{0},correlation_id{0};ManagerId source{ManagerId::Chief},destination{ManagerId::Chief};MessageType type{MessageType::Event};Priority priority{Priority::Normal};std::uint32_t timestamp_ms{0},timeout_ms{1000};std::uint16_t payload_size{0};};
struct Message{MessageHeader header{};std::array<std::uint8_t,kMaxPayloadBytes> payload{};};
constexpr bool valid_message(const Message&m){return m.header.major==kProtocolMajor&&static_cast<std::uint8_t>(m.header.source)>=1&&static_cast<std::uint8_t>(m.header.source)<=8&&static_cast<std::uint8_t>(m.header.destination)>=1&&static_cast<std::uint8_t>(m.header.destination)<=8&&m.header.payload_size<=kMaxPayloadBytes&&m.header.timeout_ms>0;}
}
