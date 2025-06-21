#include "ServerMap.hpp"


ServerMap::ServerMap(){

    createMap();
    showMap();
    std::cout << "ServerMap initialized.\n";
}
void ServerMap::createMap(){
    
    for (int i = 0; i < 10; ++i) {
        std::vector<Tile> row;
        for (int j = 0; j < 10; ++j) {
            Tile tile;
            // if(j==0 || j==9 || i==0 || i==9){
            //     tile.type = static_cast<uint8_t>(TileType::Mountain); // Bordure
            // }
            if(j==0 and i==0){
                tile.type = static_cast<uint8_t>(TileType::Mountain);
            }
            if(i==0 and j==9){
                tile.type = static_cast<uint8_t>(TileType::Water);
            }
            row.push_back(tile);
        }
        map.push_back(row);
    }

    
}

void ServerMap::showMap(){
    
    for(const auto& row : map) {
        for(const auto& tile : row) {
            std::cout << static_cast<int>(tile.type) << " ";
        }
        std::cout << "\n";
    }
}

const std::vector<std::vector<Tile>>& ServerMap::getMap() const {
    return map;
}

std::vector<uint8_t> ServerMap::serialize() const {
    std::vector<uint8_t> data;
    // Exemple simple : 10x10, chaque case = 1 octet (type)
    data.push_back(10); // largeur
    data.push_back(10); // hauteur
    for (const auto& row : map) {
        for (const auto& tile : row) {
            data.push_back(tile.type); // ou static_cast<uint8_t>(tile.type) si enum
        }
    }
    return data;
}