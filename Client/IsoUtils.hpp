#pragma once
#include <SFML/Graphics.hpp>
#include "Constant.hpp"
#include <vector>
#include <cmath>


namespace IsoUtils {
    sf::Vector2f cartesianToIsometric(int x, int y);
    sf::Vector2i isometricToCartesian(float isoX, float isoY);
    sf::Vector2i getTilePosition(sf::Vector2f pos);
}