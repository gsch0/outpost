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
    void showMap();
    void loadMap(std::vector<std::vector<Cell>>& mapData);
    void render(sf::RenderWindow& windowRef,sf::View cameraView);
    sf::Vector2f cartesianToIsometric(int x, int y);
    bool isBlocked(int x,int y) const;
    int getWidth() const { return map[0].size(); }
    int getHeight() const { return map.size(); }
    const std::vector<std::vector<Cell>>& getMap() const { return map; }

    std::vector<std::vector<Cell>>& getMap() { return map; }
    

private:
    std::vector<std::vector<Cell>> map; // Représentation de la carte
    
    sf::Texture tileset;
    sf::Texture tilesetinside;
};