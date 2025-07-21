#pragma once
#include <vector>
#include "MapData.hpp"
#include <iostream>
struct Cell {
    std::vector<Tile> tiles;

    void addTile(const Tile& tile) {
        tiles.push_back(tile);
    }

    const Tile* getTopTile() const {
        if (tiles.empty()) return nullptr;
        return &tiles.back(); // dernier = plus haut dans la pile
    }

    void clear() {
        tiles.clear();
    }

    bool isWalkable() const {
        for (const auto& tile : tiles) {
            if (!tile.isWalkable) {
                // std::cout << "Cell is not walkable\n";
                return false;
            }
        }
        return true;
    }
};
