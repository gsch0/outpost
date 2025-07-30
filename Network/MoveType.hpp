#pragma once

#include <cstdint>

enum class MoveType : uint8_t {
    None = 0,
    Up = 1,
    Right = 2,
    Down = 3,
    Left = 4,
    UpRight = 5,
    UpLeft = 6,
    DownRight = 7,
    DownLeft = 8,
};

enum class MonsterType : uint8_t {
    Zombie = 0,
    Slime = 1,
    // Add more monster types as needed
};