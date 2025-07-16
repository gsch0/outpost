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

    // Position centrale
    placeTile(x, y, tile);
    std::cout << "Placing cluster at (" << x << ", " << y << ") with type " << static_cast<int>(type) << "\n";

    // Fonction utilitaire locale pour vérifier si la tuile en (x,y) est du type Grass
    auto isGrass = [&](int cx, int cy) -> bool {
        if (cy < 0 || cy >= map.size() || cx < 0 || cx >= map[cy].size())
            return false;
        const Tile* top = map[cy][cx].getTopTile();
        return top && top->type == static_cast<uint8_t>(TileType::Grass);
    };
    
    // Directions autour
    if (rand() % CLUSTER_PROPAGATE_LUCK == 1 && isGrass(x, y - 1))
        placeTile(x, y - 1, tile);
    if (rand() % CLUSTER_PROPAGATE_LUCK == 1 && isGrass(x, y + 1))
        placeTile(x, y + 1, tile);
    if (rand() % CLUSTER_PROPAGATE_LUCK == 1 && isGrass(x - 1, y))
        placeTile(x - 1, y, tile);
    if (rand() % CLUSTER_PROPAGATE_LUCK == 1 && isGrass(x + 1, y))
        placeTile(x + 1, y, tile);
    if (rand() % CLUSTER_PROPAGATE_LUCK == 1 && isGrass(x - 1, y - 1))
        placeTile(x - 1, y - 1, tile);
    if (rand() % CLUSTER_PROPAGATE_LUCK == 1 && isGrass(x + 1, y - 1))
        placeTile(x + 1, y - 1, tile);
    if (rand() % CLUSTER_PROPAGATE_LUCK == 1 && isGrass(x - 1, y + 1))
        placeTile(x - 1, y + 1, tile);
    if (rand() % CLUSTER_PROPAGATE_LUCK == 1 && isGrass(x + 1, y + 1))
        placeTile(x + 1, y + 1, tile);
}



void ServerMap::printMap(const std::vector<std::vector<Cell>>& map) {
    for (int j = 0; j < height; ++j) {
        for (int i = 0; i < width; ++i) {
            const Cell& cell = map[j][i];
            for (const Tile& tile : cell.tiles) {
                std::cout << static_cast<int>(tile.type) << " ";
            }
            std::cout << " | "; // Séparateur entre les cellules
        }
        std::cout << '\n';
    }
}

void ServerMap::createMap(){
    

    map = std::vector<std::vector<Cell>>(height, std::vector<Cell>(width));
    for (int j = 0; j < height; ++j) {
        for (int i = 0; i < width; ++i) {
            placeTile(i, j, Tile(TileType::Grass, true));
        }
    }

    for (int j = 0; j < height; ++j) {
        for (int i = 0; i < width; ++i) {
            
            int r = rand()% CLUSTER_LUCK ;
            // std::cout << "Random number: " << r << std::endl;
            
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
    // printMap(map);
}

void ServerMap::placeTile(int x, int y, const Tile& tile) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        Cell& cell = map[y][x];
        const Tile* top = cell.getTopTile();
        // Empêche d'empiler un arbre sur une montagne ou une montagne sur un arbre
        if (tile.type == static_cast<uint8_t>(TileType::Tree) && top && top->type == static_cast<uint8_t>(TileType::Mountain))
            return;
        if (tile.type == static_cast<uint8_t>(TileType::Mountain) && top && top->type == static_cast<uint8_t>(TileType::Tree))
            return;
        // Tu peux ajouter d'autres règles ici si besoin
        cell.addTile(tile);
    }
}
const Cell& ServerMap::getCell(int x, int y) const {
    return map[y][x];
}

void ServerMap::showMap() {
    for (const auto& row : map) {
        for (const auto& cell : row) {
            const Tile* topTile = cell.getTopTile();
            if (topTile) {
                std::cout << static_cast<int>(topTile->type) << " ";
            } else {
                std::cout << "- ";  // Pas de tile dans la cellule
            }
        }
        std::cout << "\n";
    }
}


const std::vector<std::vector<Cell>>& ServerMap::getMap() const {
    return map;
}

std::vector<uint8_t> ServerMap::serialize() const {
    std::vector<uint8_t> data;
    uint8_t height = static_cast<uint8_t>(map.size());
    uint8_t width = height > 0 ? static_cast<uint8_t>(map[0].size()) : 0;

    data.push_back(width);
    data.push_back(height);

    for (const auto& row : map) {
        for (const auto& cell : row) {
            uint8_t numTiles = static_cast<uint8_t>(cell.tiles.size());
            data.push_back(numTiles);
            for (const Tile& tile : cell.tiles) {
                data.push_back(tile.type);
            }
        }
    }
    return data;
}
