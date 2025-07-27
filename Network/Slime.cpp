#include "Slime.hpp"
#include <iostream>
Slime::Slime()
    : Monster(50, 10, 50.f, MonsterType::Slime) {

    // Optionnel : texture pour le sprite (si tu veux le garder)
    // texture.loadFromFile("Assets/slime/Slime1_Run_full.png");
    // sprite.setTexture(texture);
    // sprite.setTextureRect(sf::IntRect(0, 0, 64, 64));
    // sprite.setOrigin(texture.getSize().x / 2, texture.getSize().y);

    // ✅ Initialisation du cercle
    circle.setRadius(32.f);  // Rayon 32 (donc diamètre 64)
    circle.setFillColor(sf::Color::Blue);
    circle.setOrigin(32.f, 32.f);  // Centre du cercle
}

void Slime::update(float deltaTime) {
    circle.move(speed * deltaTime, 0);
}

void Slime::draw(sf::RenderWindow& window) {
    // std::cout<<"drawwww"<<std::endl;
    // window.draw(sprite); // 🔁 tu peux commenter si tu veux *uniquement* le rond
    window.draw(circle);    // ✅ dessine le rond bleu
}

void Slime::setPosition(float x, float y) {
    circle.setPosition(x, y);
}
sf::Vector2f Slime::getPosition() const {
    return circle.getPosition();
}

std::unique_ptr<Monster> Slime::clone() const {
    return std::make_unique<Slime>(*this);
}