#pragma once
#include "Monster.hpp"
#include <SFML/Graphics.hpp>

class Slime : public Monster {
public:
    Slime();
    void update(float deltaTime) override;
    void draw(sf::RenderWindow& window) override;
    void setPosition(float x, float y) override;
    sf::Vector2f getPosition() const override;
    std::unique_ptr<Monster> clone() const override ;
private:
    sf::CircleShape circle;

};
