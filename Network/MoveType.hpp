#pragma once

#include <cstdint>

enum class MoveType : uint8_t {
    None = 0,
    Up = 1,
    Right = 2,
    Down = 3,
    Left = 4,
};