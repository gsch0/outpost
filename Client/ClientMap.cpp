#include "ClientMap.hpp"

ClientMap::ClientMap(){
    
    if (!tileset.loadFromFile("Assets/spritesheet.png")) {
        std::cerr << "Erreur : échec du chargement du tileset.\n";
        std::exit(1);
    }


    
}
void ClientMap::loadMap(std::vector<std::vector<Tile>>& mapData) {
    map = mapData;
    showMap();
}

void ClientMap::showMap(){
    for (const auto& row : map) {
        for (const auto& tile : row) {
            std::cout << static_cast<int>(tile.type) << " ";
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


void ClientMap::render(sf::RenderWindow& windowRef) {
    int width = map[0].size();
    int height = map.size();
    const float scale = 3.f;

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Tile& tile = map[y][x];
            sf::Sprite sprite;
            sprite.setTexture(tileset);
            switch (tile.type) {
                case static_cast<uint8_t>(TileType::Grass):
                    sprite.setTextureRect(sf::IntRect(8 * TILE_WIDTH, 0 * TILE_HEIGHT, TILE_WIDTH, TILE_HEIGHT));
                    break;
                case static_cast<uint8_t>(TileType::Mountain):
                    sprite.setTextureRect(sf::IntRect(9 * TILE_WIDTH, 5 * TILE_HEIGHT, TILE_WIDTH, TILE_HEIGHT));
                    break;
                case static_cast<uint8_t>(TileType::Water):
                    sprite.setTextureRect(sf::IntRect(0 * TILE_WIDTH, 10 * TILE_HEIGHT, TILE_WIDTH, TILE_HEIGHT));
                    break;
                default:
                    sprite.setTextureRect(sf::IntRect(0, 0, TILE_WIDTH, TILE_HEIGHT));
            }

            sf::Vector2f pos = cartesianToIsometric(x, y,TILE_WIDTH*scale,TILE_HEIGHT*scale);
            sprite.setOrigin(TILE_WIDTH / 2.f, TILE_HEIGHT);
            sprite.setScale(scale, scale);
            sprite.setPosition(pos.x + 400.f, pos.y + 200.f);
            
            windowRef.draw(sprite);
        }
    }
    // const float scale = 2.f;

    // int width = map[0].size();
    // int height = map.size();

    // sf::Vector2u windowSize = windowRef.getSize();

    // // Calcul du centre de la fenêtre
    // float windowCenterX = windowSize.x / 2.f;
    // float windowCenterY = windowSize.y / 2.f;

    // // Décalage pour que le haut et le bas de la carte soient alignés
    // float mapTopY = cartesianToIsometric(0, 0, TILE_WIDTH, TILE_HEIGHT).y * scale;
    // float mapBottomY = cartesianToIsometric(width - 1, height - 1, TILE_WIDTH, TILE_HEIGHT).y * scale;
    // float mapCenterY = (mapTopY + mapBottomY) / 2.f;

    // float mapLeftX = cartesianToIsometric(0, height - 1, TILE_WIDTH, TILE_HEIGHT).x * scale;
    // float mapRightX = cartesianToIsometric(width - 1, 0, TILE_WIDTH, TILE_HEIGHT).x * scale;
    // float mapCenterX = (mapLeftX + mapRightX) / 2.f;

    // for (int y = 0; y < height; ++y) {
    //     for (int x = 0; x < width; ++x) {
    //         Tile& tile = map[y][x];

    //         sf::Vector2f isoPos = cartesianToIsometric(x, y, TILE_WIDTH, TILE_HEIGHT);

    //         sf::Sprite sprite;
    //         sprite.setTexture(tileset);
    //         switch (tile.type) {
    //             case static_cast<uint8_t>(TileType::Grass):
    //                 sprite.setTextureRect(sf::IntRect(1 * TILE_WIDTH, 2 * TILE_HEIGHT, TILE_WIDTH, TILE_HEIGHT));
    //                 break;
    //             case static_cast<uint8_t>(TileType::Mountain):
    //                 sprite.setTextureRect(sf::IntRect(9 * TILE_WIDTH, 5 * TILE_HEIGHT, TILE_WIDTH, TILE_HEIGHT));
    //                 break;
    //             case static_cast<uint8_t>(TileType::Water):
    //                 sprite.setTextureRect(sf::IntRect(0 * TILE_WIDTH, 10 * TILE_HEIGHT, TILE_WIDTH, TILE_HEIGHT));
    //                 break;
    //             default:
    //                 sprite.setTextureRect(sf::IntRect(0, 0, TILE_WIDTH, TILE_HEIGHT));
    //         }

    //         sprite.setOrigin(TILE_WIDTH / 2.f, TILE_HEIGHT);
    //         sprite.setScale(scale, scale);

    //         // Nouveau centrage parfait
    //         float drawX = isoPos.x * scale + windowCenterX - mapCenterX;
    //         float drawY = isoPos.y * scale + windowCenterY - mapCenterY;

    //         sprite.setPosition(drawX, drawY);

    //         windowRef.draw(sprite);
    //     }
    // }
}
