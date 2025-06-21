#pragma once
#include "../Network/MapData.hpp"
#include <vector>
#include <iostream>

class ServerMap{


    public:
        ServerMap();
        void createMap();
        void showMap();
        const std::vector<std::vector<Tile>>& getMap() const;
        std::vector<uint8_t> serialize() const;
    private:
        std::vector<std::vector<Tile>> map; // Représentation de la carte
        
        

};