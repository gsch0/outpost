#include "ClientMap.hpp"
#include "IsoUtils.hpp"

ClientMap::ClientMap() {
    if (!tileset.loadFromFile("Assets/spritesheet.png")) {
        std::cerr << "Erreur : échec du chargement du tileset.\n";
        std::exit(1);
    }
}

void ClientMap::loadMap(std::vector<std::vector<Cell>>& mapData) {
    map = mapData;
    std::cout << "Load map...\n";
    
}

bool ClientMap::isBlocked(int x, int y) const {
    return !map[y][x].isWalkable();
}

void ClientMap::showMap() {
    for (const auto& row : map) {
        for (const auto& tile : row) {
            std::cout << static_cast<int>(tile.getTopTile()->type) << " ";
        }
        std::cout << "\n";
    }
}

// ✅ Conversion cartésienne → isométrique
sf::Vector2f ClientMap::cartesianToIsometric(int x, int y) {
    return {
        (x - y) * (TILE_WIDTH*SCALE / 2.f),
        (x + y) * (TILE_VISIBLE_HEIGHT*SCALE / 2.f)
    };
}

void ClientMap::render(sf::RenderWindow& windowRef, sf::View cameraView) {
    if (map.empty()) return;
    
    int mapWidth = map[0].size();
    int mapHeight = map.size();
    std::cout<<mapWidth<<" , "<<mapHeight<<std::endl;

    const int SCALED_WIDTH = TILE_WIDTH * SCALE;
    const int SCALED_VISIBLE_HEIGHT = TILE_VISIBLE_HEIGHT * SCALE;

    // 🧾 Zone de rendu étendue (avec padding)
    float padding = 100.f;
    sf::FloatRect visibleArea(
        cameraView.getCenter().x - cameraView.getSize().x / 2 - padding,
        cameraView.getCenter().y - cameraView.getSize().y / 2 - padding,
        cameraView.getSize().x + 2 * padding,
        cameraView.getSize().y + 2 * padding
    );

    // 📊 Calcul du nombre maximal de couches
    int maxLayers = 0;
    for (const auto& row : map)
        for (const auto& cell : row)
            maxLayers = std::max(maxLayers, static_cast<int>(cell.tiles.size()));

    // 🧱 Rendu couche par couche
    
    for (int layer = 0; layer < maxLayers; ++layer) {
        for (int y = 0; y < mapHeight; ++y) {
            for (int x = 0; x < mapWidth; ++x) {
                const Cell& cell = map[y][x];
                if (layer >= static_cast<int>(cell.tiles.size()))
                    continue;

                const Tile& tile = cell.tiles[layer];

                sf::Vector2f pos = cartesianToIsometric(x, y);

                // ✅ Ignore les tuiles hors de l'écran
                if (!visibleArea.intersects(sf::FloatRect(pos.x, pos.y, SCALED_WIDTH, SCALED_VISIBLE_HEIGHT)))
                    continue;

                sf::Sprite sprite;
                sprite.setTexture(tileset);

                // 🎨 Sélection de la texture selon le type
                switch (tile.type) {
                    case static_cast<uint8_t>(TileType::Grass):
                        sprite.setTextureRect({ 6 * TILE_WIDTH, 2 * 32, TILE_WIDTH, 32 });
                        break;
                    case static_cast<uint8_t>(TileType::Rock):
                        sprite.setTextureRect({ 9 * TILE_WIDTH, 5 * 32, TILE_WIDTH, 32 });
                        break;
                    case static_cast<uint8_t>(TileType::Water):
                        sprite.setTextureRect({ 0 * TILE_WIDTH, 10 * 32, TILE_WIDTH, 32 });
                        break;
                    case static_cast<uint8_t>(TileType::Tree):
                        sprite.setTextureRect({ 6 * TILE_WIDTH, 4 * 32, TILE_WIDTH, 32 });
                        break;
                    case static_cast<uint8_t>(TileType::CraftingTable):
                        sprite.setTextureRect({ 9 * TILE_WIDTH, 8 * 32, TILE_WIDTH, 32 });
                        break;
                    default:
                        sprite.setTextureRect({ 0, 0, TILE_WIDTH, 32 });
                        break;
                }

                // 🎯 Origine : centre bas visible = (16, 24)
                sprite.setOrigin(TILE_WIDTH / 2.f, 24.f);
                sprite.setScale(SCALE, SCALE);

                // 🧱 Décalage vertical en cas de couches empilées
                float layerOffset = layer * (TILE_VISIBLE_HEIGHT * SCALE / 2.f) ;
                sprite.setPosition(pos.x, pos.y -layerOffset);

                
               

                // 🎯 On ne surligne que la tuile supérieure (top tile)
                sf::Vector2f worldPos = windowRef.mapPixelToCoords(sf::Mouse::getPosition(windowRef));
                sf::Vector2i mouseTile = IsoUtils::getTilePosition(worldPos);
                bool isTopTile = (layer == static_cast<int>(cell.tiles.size()) - 1);
                bool isMouseOver = (sf::Vector2i(x, y) == mouseTile);

                if (isTopTile && isMouseOver) {
                    
                    sprite.setColor(sf::Color(0, 255, 0, 255)); // Surlignage jaune semi-transparent
                    
                }
                
            
                windowRef.draw(sprite);
            }
        }
    }
   
}
