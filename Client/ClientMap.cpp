#include "ClientMap.hpp"

ClientMap::ClientMap(){
    
    if (!tileset.loadFromFile("Assets/spritesheet.png")) {
        std::cerr << "Erreur : échec du chargement du tileset.\n";
        std::exit(1);
    }


    
}
void ClientMap::loadMap(std::vector<std::vector<Cell>>& mapData) {
    map = mapData;
    std::cout << "Load map...\n";
    showMap();
}

void ClientMap::showMap(){
    for (const auto& row : map) {
        for (const auto& tile : row) {
            std::cout << static_cast<int>(tile.getTopTile()->type) << " ";
        }
        std::cout << "\n";
    }
}

sf::Vector2f ClientMap::cartesianToIsometric(int x, int y, int tileWidth, int tileHeight) {
    return {
        (x - y) * tileWidth / 2.f,
        (x + y) * tileHeight / 4.f
    };
}


void ClientMap::render(sf::RenderWindow& windowRef, sf::View cameraView) {
    
    int width = map[0].size();
    int height = map.size();
    const float scale = 3.f;

    // Étape 1 : déterminer le nombre max de couches sur toute la carte
    int maxLayers = 0;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int layerCount = static_cast<int>(map[y][x].tiles.size());
            if (layerCount > maxLayers)
                maxLayers = layerCount;
        }
    }

    float padding = 100.f;
    sf::FloatRect visibleArea(
        cameraView.getCenter().x - cameraView.getSize().x / 2 - padding,
        cameraView.getCenter().y - cameraView.getSize().y / 2 - padding,
        cameraView.getSize().x + 2 * padding,
        cameraView.getSize().y + 2 * padding
    );

    // Étape 2 : boucle par couche
    for (int layer = 0; layer < maxLayers; ++layer) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {

                const Cell& cell = map[y][x];
                if (layer >= static_cast<int>(cell.tiles.size()))
                    continue;  // Pas de tuile à ce layer pour cette cellule

                sf::Vector2f pos = cartesianToIsometric(x, y, TILE_WIDTH * scale, TILE_HEIGHT * scale);

                if (!visibleArea.intersects(sf::FloatRect(pos.x, pos.y, TILE_WIDTH * scale, TILE_HEIGHT * scale)))
                    continue;

                const Tile& tile = cell.tiles[layer];

                sf::Sprite sprite;
                sprite.setTexture(tileset);

                switch (tile.type) {
                    case static_cast<uint8_t>(TileType::Grass):
                        sprite.setTextureRect(sf::IntRect( 6* TILE_WIDTH, 2 * TILE_HEIGHT, TILE_WIDTH, TILE_HEIGHT));
                        break;
                    case static_cast<uint8_t>(TileType::Mountain):
                        sprite.setTextureRect(sf::IntRect(9 * TILE_WIDTH, 5 * TILE_HEIGHT, TILE_WIDTH, TILE_HEIGHT));
                        break;
                    case static_cast<uint8_t>(TileType::Water):
                        sprite.setTextureRect(sf::IntRect(0 * TILE_WIDTH, 10 * TILE_HEIGHT, TILE_WIDTH, TILE_HEIGHT));
                        break;
                    case static_cast<uint8_t>(TileType::Tree):
                        sprite.setTextureRect(sf::IntRect(6 * TILE_WIDTH, 4 * TILE_HEIGHT, TILE_WIDTH, TILE_HEIGHT));
                        break;
                    default:
                        sprite.setTextureRect(sf::IntRect(0, 0, TILE_WIDTH, TILE_HEIGHT));
                }

                sprite.setOrigin(TILE_WIDTH / 2.f, TILE_HEIGHT);
                sprite.setScale(scale, scale);
                float verticalOffset = layer * (TILE_HEIGHT * scale / 4.f);
                sprite.setPosition(pos.x, pos.y - verticalOffset);

                windowRef.draw(sprite);
            }
        }
    }

}
