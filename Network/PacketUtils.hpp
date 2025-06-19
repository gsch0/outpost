#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <optional> 


enum class PacketType : uint8_t {
    Unknown =0,
    IdPacket = 1,
    TextMessage = 2,
    PlayerPosition = 3,
    PlayerAction = 4,
    // ...
};
PacketType getPacketType(const uint8_t* data, size_t size);
std::vector<uint8_t> createIdPacket(uint8_t id);
std::optional<uint8_t> decodeIdPacket(const uint8_t* data, size_t size);
