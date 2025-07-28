#pragma once
#include <cstdint>
#include <string>
enum class TileType : uint8_t {
    Grass = 0,
    Water = 1,
    Rock = 2,
    Tree = 3,
    CraftingTable = 4,
    Wardrobe = 5,
    WoodenBarricade = 8,
    StoneBarricade = 9,
};



struct Tile {
    uint8_t type;
    bool isWalkable;
    uint16_t hp; // Position X de la tuile

    Tile() : type(0), isWalkable(true),hp(65535) {}
    Tile(TileType t, bool walkable, uint16_t hp = 	65535) : type(static_cast<uint8_t>(t)), isWalkable(walkable),hp(static_cast<uint16_t>(hp)) {}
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
        case TileType::CraftingTable: return "CraftingTable";
        case TileType::Wardrobe: return "Wardrobe";
        case TileType::WoodenBarricade: return "WoodenBarricade";
        case TileType::StoneBarricade: return "StoneBarricade";
        
        default: return "Unknown";
    }
}