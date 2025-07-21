#pragma once
#include "../Network/MapData.hpp"
#include <vector>
#include <iostream>
#include "../Network/Cell.hpp"
#include <random>
#define CLUSTER_LUCK 35
#define CLUSTER_PROPAGATE_LUCK 10

class ServerMap{


    public:
        ServerMap();
        void createMap();
        void showMap();
        void printMap(const std::vector<std::vector<Cell>>& map);
        void placeCluster(int x, int y, int width, int height, TileType type);
        const std::vector<std::vector<Cell>>& getMap() const;
        const Cell& getCell(int x, int y) const;
        void placeTile(int x, int y, const Tile& tile);
        std::vector<uint8_t> serialize() const;
    private:
        std::vector<std::vector<Cell>> map; // Représentation de la carte
        int width = 10;
        int height = 10;
        std::mt19937 gen;
        std::uniform_int_distribution<> distribCluster;
        std::uniform_int_distribution<> distribPropagate;
        
        

};