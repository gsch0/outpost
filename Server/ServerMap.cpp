#include "ServerMap.hpp"


ServerMap::ServerMap(){

    createMap();
    showMap();
    std::cout << "ServerMap initialized.\n";
}


void ServerMap::placeCluster(int x, int y, int width, int height, TileType type) {
    Tile tile;
    tile.type = static_cast<uint8_t>(type);
    tile.isWalkable = false;

    // Vérifie si (x, y) est dans la map
    if (x >= 0 && x < width && y >= 0 && y < height) {
        map[y][x] = tile;
    }

    // Haut
    if (y > 0 && rand() % 3 == 1) {
        map[y - 1][x] = tile;
    }

    // Bas
    if (y < height - 1 && rand() % 3 == 1) {
        map[y + 1][x] = tile;
    }

    // Gauche
    if (x > 0 && rand() % 3 == 1) {
        map[y][x - 1] = tile;
    }

    // Droite
    if (x < width - 1 && rand() % 3 == 1) {
        map[y][x + 1] = tile;
    }

    // Haut-gauche
    if (x > 0 && y > 0 && rand() % 3 == 1) {
        map[y - 1][x - 1] = tile;
    }

    // Haut-droite
    if (x < width - 1 && y > 0 && rand() % 3 == 1) {
        map[y - 1][x + 1] = tile;
    }

    // Bas-gauche
    if (x > 0 && y < height - 1 && rand() % 3 == 1) {
        map[y + 1][x - 1] = tile;
    }

    // Bas-droite
    if (x < width - 1 && y < height - 1 && rand() % 3 == 1) {
        map[y + 1][x + 1] = tile;
    }
}



void ServerMap::createMap(){
    int width = 30;
    int height = 30;

    map = std::vector<std::vector<Tile>>(height, std::vector<Tile>(width));
    for (int j = 0; j < height; ++j) {
        for (int i = 0; i < width; ++i) {
        
            int r = rand()%20;
            std::cout << "Random number: " << r << std::endl;
            
            switch (r)
            {
            case 1:
                
                placeCluster(i, j, 10, 10, TileType::Mountain);
                break;
            case 2:
                placeCluster(i, j, 10, 10, TileType::Tree);
                break;
            default:
                break;
            }

        }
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
    data.push_back(30); // largeur
    data.push_back(30); // hauteur
    for (const auto& row : map) {
        for (const auto& tile : row) {
            data.push_back(tile.type); // ou static_cast<uint8_t>(tile.type) si enum
        }
    }
    return data;
}