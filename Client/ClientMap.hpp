#pragma once
#include <vector>
#include <cstdint>  
#include "../Network/MapData.hpp"
#include "../Network/Cell.hpp"

#include <iostream>
#include <SFML/Graphics.hpp>

class ClientMap {
public:
    ClientMap();
    void showMap();
    void loadMap(std::vector<std::vector<Cell>>& mapData);
    void render(sf::RenderWindow& windowRef,sf::View cameraView);
    sf::Vector2f cartesianToIsometric(int x, int y, int tileWidth, int tileHeight);

private:
    std::vector<std::vector<Cell>> map; // Représentation de la carte
    const int TILE_WIDTH  = 32;
    const int TILE_HEIGHT = 32;
    sf::Texture tileset;
};