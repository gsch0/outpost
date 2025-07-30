#include "Zombie.hpp"
#include <iostream>

Zombie::Zombie()
    : Monster(0, "Zombie", 50, 10, 300.f, MonsterType::Zombie) {
    if (!zombieTexture.loadFromFile("Assets/zombie.png")) {
        std::cerr << "Erreur : Impossible de charger la texture zombie.png" << std::endl;
    }
    sprite.setTexture(zombieTexture);
    sprite.setTextureRect(sf::IntRect(0, 4 * 32, 32, 32));
    sprite.scale(3.f, 3.f);
    sprite.setOrigin(16, 32);
}

Zombie::Zombie(uint8_t id)
    : Monster(id, "Zombie", 50, 10, 15.f, MonsterType::Zombie) {
    if (!zombieTexture.loadFromFile("Assets/zombie.png")) {
        std::cerr << "Erreur : Impossible de charger la texture zombie.png" << std::endl;
    }
    sprite.setTexture(zombieTexture);
    sprite.setTextureRect(sf::IntRect(0, 4 * 32, 32, 32));
    sprite.scale(3.f, 3.f);
    sprite.setOrigin(16, 32);
}

void Zombie::update(float deltaTime) {
    Monster::update(deltaTime);
    // Ajoute ici des comportements spécifiques au zombie si nécessaire
}

void Zombie::setPosition(float x, float y) {
    Monster::setPosition(x, y);
}

sf::Vector2f Zombie::getPosition() const {
    return Monster::getPosition();
}

void Zombie::setTargetPosition(sf::Vector2f pos) {
    Monster::setTargetPosition(pos);
}

std::unique_ptr<Monster> Zombie::clone() const {

    auto cloned = std::make_unique<Zombie>(id);
    cloned->setPosition(getPosition().x, getPosition().y);
    cloned->setTargetPosition(targetPosition);
    cloned->setHealth(health);

    return cloned;
}

void Zombie::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}