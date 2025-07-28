#include "Zombie.hpp"
#include <iostream>
Zombie::Zombie()
    : Monster(50, 10, 50.f, MonsterType::Zombie) {

    if (!zombieTexture.loadFromFile("Assets/zombie.png")) {
        std::cerr << "Erreur : Impossible de charger la texture zombie.png" << std::endl;
    }
    sprite.setTexture(zombieTexture);
    sprite.setTextureRect(sf::IntRect(0, 4*32, 32, 32));
    sprite.scale(3.f, 3.f);
    sprite.setOrigin(16, 32); // si 32x32



}

void Zombie::update(float deltaTime) {
    sprite.move(speed * deltaTime, 0);
}

void Zombie::draw(sf::RenderWindow& window) {
    // std::cout<<"drawwww"<<std::endl;
     // 🔁 tu peux commenter si tu veux *uniquement* le rond
    // window.draw(circle);    // ✅ dessine le rond bleu
    window.draw(sprite);
}

void Zombie::setPosition(float x, float y) {
    // circle.setPosition(x, y);
    sprite.setPosition(x,y);
}
sf::Vector2f Zombie::getPosition() const {
    return sprite.getPosition();
}

std::unique_ptr<Monster> Zombie::clone() const {
    return std::make_unique<Zombie>(*this);
}