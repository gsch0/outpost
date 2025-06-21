#pragma once
#include <cstdint>

enum class TileType : uint8_t {
    Grass = 0,
    Water = 1,
    Mountain = 2,
    Forest = 3,
    Desert = 4,
    Road = 5
};

struct Tile{
    uint8_t type; 
    bool isWalkable;
    Tile() : type(0), isWalkable(true) {}
};
