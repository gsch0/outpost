#include "IsoUtils.hpp"
#include "Constant.hpp"
#include <cmath>

namespace IsoUtils {

sf::Vector2i isometricToCartesian(float isoX, float isoY) {
    float halfTileWidth = TILE_WIDTH * SCALE / 2.f;
    float halfTileHeight = TILE_VISIBLE_HEIGHT * SCALE / 2.f;

    float x = (isoY / halfTileHeight + isoX / halfTileWidth) / 2.f;
    float y = (isoY / halfTileHeight - isoX / halfTileWidth) / 2.f;

    return { static_cast<int>(std::floor(x)+1), static_cast<int>(std::floor(y)+1) };
}

sf::Vector2f cartesianToIsometric(int x, int y) {
    return {
        (x - y) * (TILE_WIDTH / 2.f) * SCALE,
        (x + y) * (TILE_VISIBLE_HEIGHT / 2.f) * SCALE
    };
}

sf::Vector2i getTilePosition(sf::Vector2f pos) {
    return isometricToCartesian(pos.x, pos.y);
}

}
