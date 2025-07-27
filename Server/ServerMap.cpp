#include "ServerMap.hpp"


ServerMap::ServerMap(): gen(std::random_device{}()), 
      distribCluster(0, CLUSTER_LUCK - 1) ,
      distribPropagate(0, CLUSTER_PROPAGATE_LUCK - 1) {

    createMap();
    
    std::cout << "ServerMap initialized.\n";
}


void ServerMap::placeCluster(int x, int y, int width, int height, TileType type) {
    

    placeTile(x, y, Tile(type, false,100));

    auto isGrass = [&](int cx, int cy) -> bool {
        if (cy < 0 || cy >= map.size() || cx < 0 || cx >= map[cy].size())
            return false;
        const Tile* top = map[cy][cx].getTopTile();
        return top && top->type == static_cast<uint8_t>(TileType::Grass);
    };

    if (distribPropagate(gen) == 1 && isGrass(x, y - 1))
        placeTile(x, y - 1, Tile(type, false,100));
    if (distribPropagate(gen) == 1 && isGrass(x, y + 1))
        placeTile(x, y + 1, Tile(type, false,100));
    if (distribPropagate(gen) == 1 && isGrass(x - 1, y))
        placeTile(x - 1, y, Tile(type, false,100));
    if (distribPropagate(gen) == 1 && isGrass(x + 1, y))
        placeTile(x + 1, y, Tile(type, false,100));
    if (distribPropagate(gen) == 1 && isGrass(x - 1, y - 1))
        placeTile(x - 1, y - 1, Tile(type, false,100));
    if (distribPropagate(gen) == 1 && isGrass(x + 1, y - 1))
        placeTile(x + 1, y - 1, Tile(type, false,100));
    if (distribPropagate(gen) == 1 && isGrass(x - 1, y + 1))
        placeTile(x - 1, y + 1, Tile(type, false,100));
    if (distribPropagate(gen) == 1 && isGrass(x + 1, y + 1))
        placeTile(x + 1, y + 1,Tile(type, false,100));
}



void ServerMap::printMap(const std::vector<std::vector<Cell>>& map) {
    for (int j = 0; j < HEIGHT; ++j) {
        for (int i = 0; i < WIDTH; ++i) {
            const Cell& cell = map[j][i];
            for (const Tile& tile : cell.tiles) {
                std::cout << static_cast<int>(tile.type) << " ";
            }
            std::cout << " | "; // Séparateur entre les cellules
        }
        std::cout << 'A\n';
    }
}

void ServerMap::createMap() {
    map = std::vector<std::vector<Cell>>(HEIGHT, std::vector<Cell>(WIDTH));
    for (int j = 0; j < HEIGHT; ++j) {
        for (int i = 0; i < WIDTH; ++i) {
            placeTile(i, j, Tile(TileType::Grass, true));
        }
    }

    for (int j = 0; j < HEIGHT; ++j) {
        for (int i = 0; i < WIDTH; ++i) {
            int r = distribCluster(gen);
            switch (r) {
                case 1:
                    placeCluster(i, j, 10, 10, TileType::Rock);
                    break;
                case 2:
                    placeCluster(i, j, 10, 10, TileType::Tree);
                    break;
                default:
                    break;
            }
        }
    }
    placeTile(125,125, Tile(TileType::CraftingTable, false,100));

}

void ServerMap::placeTile(int x, int y, const Tile& tile) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        Cell& cell = map[y][x];
        const Tile* top = cell.getTopTile();
        // Empêche d'empiler un arbre sur une montagne ou une montagne sur un arbre
        if (tile.type == static_cast<uint8_t>(TileType::Tree) && top && top->type == static_cast<uint8_t>(TileType::Rock))
            return;
        if (tile.type == static_cast<uint8_t>(TileType::Rock) && top && top->type == static_cast<uint8_t>(TileType::Tree))
            return;
        // Tu peux ajouter d'autres règles ici si besoin
        cell.addTile(tile);
    }
}
Cell& ServerMap::getCell(int x, int y){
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

bool ServerMap::isInBounds(int x, int y) const {
    return x >= 0 && y >= 0 && x < WIDTH && y < HEIGHT;
}

const std::vector<std::vector<Cell>>& ServerMap::getMap() const {
    return map;
}


