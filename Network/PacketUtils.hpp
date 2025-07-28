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
#include <tuple>
#include "MapData.hpp"
#include <string>
#include "ItemId.hpp"
#include <memory> 
#include "Monster.hpp"
#include "Zombie.hpp"
#include <iomanip>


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
    Collect =9,
    InventoryMove = 10,
    MapUpdate = 11,
    Craft = 12,
    PlaceTile=13,
    GamePhase = 14, // Nouveau type de paquet pour la phase du jeu
    MonsterData = 15,
    RequestMap = 16, // Nouveau: demande de map
    // ...
};

enum class GamePhase {
    Day,
    Night
};



struct CollectPacketData {
    uint8_t playerId;
    TileType tileType;
    sf::Vector2i tilePos;
    Item itemUsed;
};


PacketType getPacketType(const uint8_t* data, size_t size);
std::vector<uint8_t> createIdPacket(uint8_t id);
std::optional<uint8_t> decodeIdPacket(const uint8_t* data, size_t size);
std::vector<uint8_t> createStartGamePacket(uint8_t nbrePlayer);
std::optional<uint8_t> decodeStartGamePacket(const uint8_t* data, size_t size);

std::vector<uint8_t> createMovesPacket(uint8_t playerId, const std::vector<MoveType>& moves);
std::optional<std::pair<uint8_t, std::vector<MoveType>>> decodeMovesPacket(const uint8_t* data, size_t size);

std::vector<uint8_t> createMapdataPacket(const std::vector<std::vector<Cell>>& map);
std::vector<std::vector<Cell>> decodeMapDataPacket(const std::vector<uint8_t>& data);


std::vector<uint8_t> createPositionPacket(uint8_t playerId, const sf::Vector2f& position);
std::optional<std::pair<uint8_t, sf::Vector2f>> decodePositionPacket(const uint8_t* data, size_t size);

std::vector<uint8_t> createInventorySyncPacket(const Inventory& inventory);
std::optional<Inventory> decodeInventorySyncPacket(const uint8_t* data, size_t size);

std::vector<uint8_t> createCollectPacket(uint8_t playerId,TileType type, const sf::Vector2i& tile,Item itemSelectitem);
std::optional<CollectPacketData> decodeCollectPacket(const uint8_t* data, size_t size);

std::vector<uint8_t> createMapUpdatePacket(uint8_t x, uint8_t y, const Cell& cell);
std::optional<std::tuple<uint8_t, uint8_t, Cell>> decodeMapUpdatePacket(const uint8_t* data, size_t size);

std::vector<uint8_t> createCraftPacket(uint8_t playerId,ItemId itemId) ;
std::optional<std::pair<uint8_t, ItemId>> decodeCraftPacket(const uint8_t* data, size_t size);


std::vector<uint8_t> createInventoryMovePacket(uint8_t playerId, size_t fromIndex, size_t toIndex);
std::optional<std::pair<uint8_t, std::pair<size_t, size_t>>> decodeInventoryMovePacket(const uint8_t* data, size_t size);

std::vector<uint8_t> createPlaceTilePacket(uint8_t playerId, const sf::Vector2i& tile, uint8_t itemId);
std::optional<std::pair<uint8_t, sf::Vector2i>> decodePlaceTilePacket(const uint8_t* data, size_t size);

std::vector<uint8_t> createPhasePacket(GamePhase phase);
std::optional<GamePhase> decodePhasePacket(const uint8_t* data, size_t size);

std::vector<uint8_t> createMonsterPacket(const std::vector<std::unique_ptr<Monster>>& monsters);
std::vector<std::unique_ptr<Monster>> decodeMonsterPacket(const uint8_t* data, size_t size) ;
void printMonsterPacket(const std::vector<uint8_t>& packet);

std::vector<uint8_t> createRequestMapPacket(); // Nouveau: demande de map
void printRawPacketBytes(const std::vector<uint8_t>& packet);