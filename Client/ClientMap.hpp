#pragma once
#include <vector>
#include <cstdint>  
#include "../Network/MapData.hpp"
#include <iostream>
#include <SFML/Graphics.hpp>

class ClientMap {
public:
    ClientMap();
    void showMap();
    void loadMap(std::vector<std::vector<Tile>>& mapData);
    void render(sf::RenderWindow& windowRef,sf::FloatRect cameraView);
    sf::Vector2f cartesianToIsometric(int x, int y, int tileWidth, int tileHeight);

private:
    std::vector<std::vector<Tile>> map; // Représentation de la carte
    const int TILE_WIDTH  = 32;
    const int TILE_HEIGHT = 32;
    sf::Texture tileset;
};