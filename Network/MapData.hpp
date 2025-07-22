#pragma once
#include <cstdint>
#include <string>
enum class TileType : uint8_t {
    Grass = 0,
    Water = 1,
    Rock = 2,
    Tree = 3,
    Desert = 4,
    Road = 5
};



struct Tile {
    uint8_t type;
    bool isWalkable;

    Tile() : type(0), isWalkable(true) {}
    Tile(TileType t, bool walkable) : type(static_cast<uint8_t>(t)), isWalkable(walkable) {}
    bool isCollectable() const {
        TileType t = static_cast<TileType>(type);
        return t == TileType::Tree || t == TileType::Rock;
    }
};

inline std::string tileTypeToString(TileType type) {
    switch (type) {
        case TileType::Grass: return "Grass";
        case TileType::Water: return "Water";
        case TileType::Rock: return "Rock";
        case TileType::Tree: return "Tree";
        case TileType::Desert: return "Desert";
        case TileType::Road: return "Road";
        default: return "Unknown";
    }
}