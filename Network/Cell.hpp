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
        return &tiles.back();
    }

    void clear() {
        tiles.clear();
    }

    bool isWalkable() const {
        for (const auto& tile : tiles) {
            if (!tile.isWalkable) return false;
        }
        return true;
    }

    void removeTopTileIfNotGround() {
        if (!tiles.empty()) {
            const Tile& top = tiles.back();
            TileType type = static_cast<TileType>(top.type);
            if (type != TileType::Grass) {
                tiles.pop_back();
            }
        }
    }

    bool isTopTileCollectable() const {
        const Tile* top = getTopTile();
        if (!top) return false;
        return top->isCollectable();
    }
};
