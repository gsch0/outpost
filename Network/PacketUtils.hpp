#pragma once

#include "MoveType.hpp"
#include "mapData.hpp"
#include "Cell.hpp"
#include <string>
#include <vector>
#include <cstdint>
#include <iostream>
#include <optional> 
#include <cstring>
#include <SFML/Graphics.hpp>
#include "Inventory.hpp"
enum class PacketType : uint8_t {
    Unknown =0,
    IdPacket = 1,
    TextMessage = 2,
    Movement = 3,
    PlayerAction = 4,
    StartGame = 5,
    Map =6,
    PlayerPosition =7,
    INVENTORY_SYNC = 8,
    InventoryAction = 9,
    // ...
};




PacketType getPacketType(const uint8_t* data, size_t size);
std::vector<uint8_t> createIdPacket(uint8_t id);
std::optional<uint8_t> decodeIdPacket(const uint8_t* data, size_t size);
std::vector<uint8_t> createStartGamePacket(uint8_t nbrePlayer);
std::optional<uint8_t> decodeStartGamePacket(const uint8_t* data, size_t size);

std::vector<uint8_t> createMovesPacket(uint8_t playerId, const std::vector<MoveType>& moves);
std::optional<std::pair<uint8_t, std::vector<MoveType>>> decodeMovesPacket(const uint8_t* data, size_t size);

std::vector<uint8_t> createMapDataPacket(const std::vector<uint8_t>& serializedMap);
std::vector<std::vector<Cell>> decodeMapPacket(const std::vector<uint8_t>& data);


std::vector<uint8_t> createPositionPacket(uint8_t playerId, const sf::Vector2f& position);
std::optional<std::pair<uint8_t, sf::Vector2f>> decodePositionPacket(const uint8_t* data, size_t size);

std::vector<uint8_t> createInventorySyncPacket(const Inventory& inventory);
std::optional<Inventory> decodeInventorySyncPacket(const uint8_t* data, size_t size);