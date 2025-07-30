#include "ClientMap.hpp"
#include "IsoUtils.hpp"

ClientMap::ClientMap() : mapChanged(true) {
    if (!tileset.loadFromFile("Assets/gametileset.png")) {
        std::cerr << "Erreur : échec du chargement du tileset.\n";
        std::exit(1);
    }
    
}

void ClientMap::loadMap(std::vector<std::vector<Cell>>& mapData) {
    if (mapData.empty() || mapData[0].empty()) {
        std::cerr << "ERREUR : Tentative de chargement d'une map vide\n";
        return;
    }
    
    map = mapData;
    mapChanged = true;
    
    // Initialise le cache des coordonnées isométriques
    initializeCache();
    
    // Calcule le nombre maximal de couches
    int maxLayers = 0;
    for (const auto& row : map) {
        for (const auto& cell : row) {
            maxLayers = std::max(maxLayers, static_cast<int>(cell.tiles.size()));
        }
    }
    
    // Initialise les vertex arrays pour chaque couche
    layerBatches.clear();
    layerBatches.resize(maxLayers);
    
    std::cout << "ClientMapOptimized : Map chargée " << map.size() << "x" << map[0].size() 
              << " avec " << maxLayers << " couches\n";
}

void ClientMap::initializeCache() {
    if (map.empty()) return;
    
    int mapWidth = map[0].size();
    int mapHeight = map.size();
    
    isoCoordinateCache.clear();
    isoCoordinateCache.resize(mapHeight);
    
    for (int y = 0; y < mapHeight; ++y) {
        isoCoordinateCache[y].resize(mapWidth);
        for (int x = 0; x < mapWidth; ++x) {
            isoCoordinateCache[y][x] = cartesianToIsometric(x, y);
        }
    }
}

void ClientMap::render(sf::RenderWindow& windowRef, sf::View cameraView) {
    if (map.empty() || map[0].empty()) return;

    sf::Vector2i mousePixelPos = sf::Mouse::getPosition(windowRef);
    sf::Vector2f mouseWorldPos = windowRef.mapPixelToCoords(mousePixelPos, cameraView);
    const float padding = 200.f; // Padding étendu pour éviter le pop-in
    
    sf::FloatRect visibleArea(
        cameraView.getCenter().x - cameraView.getSize().x / 2 - padding,
        cameraView.getCenter().y - cameraView.getSize().y / 2 - padding,
        cameraView.getSize().x + 2 * padding,
        cameraView.getSize().y + 2 * padding
    );
    
    // 🚀 Reconstruction seulement si nécessaire
    bool shouldRebuild = mapChanged || 
                        (visibleArea.left != lastVisibleArea.left ||
                         visibleArea.top != lastVisibleArea.top ||
                         visibleArea.width != lastVisibleArea.width ||
                         visibleArea.height != lastVisibleArea.height);
    
    if (shouldRebuild) {
        rebuildVertexArrays(visibleArea);
        lastVisibleArea = visibleArea;
        mapChanged = false;
    }
    
    // 🎯 RENDU ULTRA-RAPIDE : 1 draw call par couche !
    sf::RenderStates states;
    states.texture = &tileset;
    
    for (auto& batch : layerBatches) {
        if (batch.vertices.getVertexCount() > 0) {
            windowRef.draw(batch.vertices, states);
        }
    }
    
    
}

void ClientMap::rebuildVertexArrays(const sf::FloatRect& visibleArea) {
    // Clear all vertex arrays
    for (auto& batch : layerBatches) {
        batch.vertices.clear();
        batch.needsUpdate = false;
    }
    
    int mapWidth = map[0].size();
    int mapHeight = map.size();
    const int SCALED_WIDTH = TILE_WIDTH * SCALE;
    const int SCALED_VISIBLE_HEIGHT = TILE_VISIBLE_HEIGHT * SCALE;
    
    // 🚀 Culling intelligent : ne traite que les tuiles visibles
    for (int y = 0; y < mapHeight; ++y) {
        for (int x = 0; x < mapWidth; ++x) {
            const Cell& cell = map[y][x];
            const sf::Vector2f pos = isoCoordinateCache[y][x]; // Cache hit !
            
            // Culling rapide
            if (!visibleArea.intersects(sf::FloatRect(pos.x, pos.y, SCALED_WIDTH, SCALED_VISIBLE_HEIGHT))) {
                continue;
            }
            
            // Ajoute toutes les couches de cette tuile
            for (int layer = 0; layer < static_cast<int>(cell.tiles.size()); ++layer) {
                if (layer < static_cast<int>(layerBatches.size())) {
                    addTileToVertexArray(layerBatches[layer].vertices, x, y, layer, cell.tiles[layer]);
                }
            }
        }
    }
}

void ClientMap::addTileToVertexArray(sf::VertexArray& vertices, int x, int y, int layer, const Tile& tile) {
    const sf::Vector2f pos = isoCoordinateCache[y][x];
    const float layerOffset = layer * (TILE_VISIBLE_HEIGHT * SCALE / 2.f);
    
    // Position du sprite
    const float spriteX = pos.x - (TILE_WIDTH * SCALE / 2.f);
    const float spriteY = pos.y - 24.f * SCALE - layerOffset;
    
    // Coordinates des 4 coins du quad
    const float left = spriteX;
    const float right = spriteX + TILE_WIDTH * SCALE;
    const float top = spriteY;
    const float bottom = spriteY + 32.f * SCALE;
    
    // Texture coordinates
    sf::IntRect texRect = getTileTextureRect(static_cast<TileType>(tile.type));
    const float texLeft = static_cast<float>(texRect.left);
    const float texRight = static_cast<float>(texRect.left + texRect.width);
    const float texTop = static_cast<float>(texRect.top);
    const float texBottom = static_cast<float>(texRect.top + texRect.height);
    
    // Ajoute 4 vertices pour former un quad
    sf::Vertex quad[4];
    quad[0] = sf::Vertex(sf::Vector2f(left, top), sf::Color::White, sf::Vector2f(texLeft, texTop));
    quad[1] = sf::Vertex(sf::Vector2f(right, top), sf::Color::White, sf::Vector2f(texRight, texTop));
    quad[2] = sf::Vertex(sf::Vector2f(right, bottom), sf::Color::White, sf::Vector2f(texRight, texBottom));
    quad[3] = sf::Vertex(sf::Vector2f(left, bottom), sf::Color::White, sf::Vector2f(texLeft, texBottom));
    
    // Append to vertex array
    for (int i = 0; i < 4; ++i) {
        vertices.append(quad[i]);
    }
}

sf::IntRect ClientMap::getTileTextureRect(TileType type) {
    switch (type) {
        case TileType::Grass:
            return { 1 * TILE_WIDTH, 0 * 32, TILE_WIDTH, 32 };
        case TileType::Rock:
            return { 4 * TILE_WIDTH, 0 * 32, TILE_WIDTH, 32 };
        case TileType::Water:
            return { 0 * TILE_WIDTH, 0 * 32, TILE_WIDTH, 32 };
        case TileType::Tree:
            return { 3 * TILE_WIDTH, 0 * 32, TILE_WIDTH, 32 };
        case TileType::CraftingTable:
            return { 0 * TILE_WIDTH, 0 * 32, TILE_WIDTH, 32 };
        case TileType::Wardrobe:
            return { 2 * TILE_WIDTH, 0 * 32, TILE_WIDTH, 32 };
        case TileType::WoodenBarricade:
            return { 5 * TILE_WIDTH, 0 * 32, TILE_WIDTH, 32 };
        case TileType::StoneBarricade:
            return { 6 * TILE_WIDTH, 0 * 32, TILE_WIDTH, 32 };
        default:
            return { 0, 0, TILE_WIDTH, 32 };
    }
}

void ClientMap::updateTile(int x, int y, const Cell& newCell) {
    if (y >= 0 && y < static_cast<int>(map.size()) && 
        x >= 0 && x < static_cast<int>(map[y].size())) {
        map[y][x] = newCell;
        mapChanged = true; // Force rebuild lors du prochain rendu
    }
}

sf::Vector2f ClientMap::cartesianToIsometric(int x, int y) {
    return {
        (x - y) * (TILE_WIDTH * SCALE / 2.f),
        (x + y) * (TILE_VISIBLE_HEIGHT * SCALE / 2.f)
    };
}

bool ClientMap::isBlocked(int x, int y) const {
    if (y < 0 || y >= static_cast<int>(map.size()) || 
        x < 0 || x >= static_cast<int>(map[y].size())) {
        return true;
    }
    return !map[y][x].isWalkable();
}

