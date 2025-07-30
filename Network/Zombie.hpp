#pragma once
#include "Monster.hpp"
#include <SFML/Graphics.hpp>
#include <memory>

class Zombie : public Monster {
public:
    Zombie();               // Constructeur par défaut
    Zombie(uint8_t id);         // ✅ Constructeur avec ID

    void update(float deltaTime) override;
    void draw(sf::RenderWindow& window) override;
    void setPosition(float x, float y) override;
    sf::Vector2f getPosition() const override;
    std::unique_ptr<Monster> clone() const override;
    void setTargetPosition(sf::Vector2f pos) override;
   

private:
    inline static sf::Texture zombieTexture;  // Texture partagée
};
