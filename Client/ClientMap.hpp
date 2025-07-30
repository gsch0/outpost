#pragma once
#include <vector>
#include <cstdint>  
#include "../Network/MapData.hpp"
#include "../Network/Cell.hpp"
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Constant.hpp"

class ClientMap {
public:
    ClientMap();
    void loadMap(std::vector<std::vector<Cell>>& mapData);
    void render(sf::RenderWindow& windowRef, sf::View cameraView);
    void updateTile(int x, int y, const Cell& newCell);
    sf::Vector2f cartesianToIsometric(int x, int y);
    bool isBlocked(int x, int y) const;
    int getWidth() const { return map[0].size(); }
    int getHeight() const { return map.size(); }
    const std::vector<std::vector<Cell>>& getMap() const { return map; }
    std::vector<std::vector<Cell>>& getMap() { return map; }

private:
    std::vector<std::vector<Cell>> map;
    sf::Texture tileset;
    
    // 🚀 OPTIMISATIONS PERFORMANCE
    struct LayerBatch {
        sf::VertexArray vertices;
        bool needsUpdate;
        
        LayerBatch() : vertices(sf::Quads), needsUpdate(true) {}
    };
    
    std::vector<LayerBatch> layerBatches;
    sf::FloatRect lastVisibleArea;
    bool mapChanged;
    
    // Cache pour les coordonnées isométriques
    std::vector<std::vector<sf::Vector2f>> isoCoordinateCache;
    
    void rebuildVertexArrays(const sf::FloatRect& visibleArea);
    void addTileToVertexArray(sf::VertexArray& vertices, int x, int y, int layer, const Tile& tile);
    sf::IntRect getTileTextureRect(TileType type);
    void initializeCache();


    
    // Méthode pour mettre à jour la tuile survolée
};
