#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <optional> 


enum class PacketType : uint8_t {
    Unknown =0,
    IdPacket = 1,
    TextMessage = 2,
    Movement = 3,
    PlayerAction = 4,
    StartGame = 5,
    // ...
};

// enum class MoveType : uint8_t {
//     None = 0,
//     Up=1,
//     Right=2,
//     Down =3,
//     Left=4,
// };


PacketType getPacketType(const uint8_t* data, size_t size);
std::vector<uint8_t> createIdPacket(uint8_t id);
std::optional<uint8_t> decodeIdPacket(const uint8_t* data, size_t size);
std::vector<uint8_t> createStartGamePacket(uint8_t nbrePlayer);
std::optional<uint8_t> decodeStartGamePacket(const uint8_t* data, size_t size);

// std::vector<uint8_t> createMovesPacket(const std::vector<MoveType>& moves);
// std::optional<std::vector<MoveType>> decodeMovesPacket(const uint8_t* data, size_t size)