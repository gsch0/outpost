#include "Monster.hpp"
#include <iostream>
Monster::Monster(int health, int damage, float speed, MonsterType type)
    : health(health), damage(damage), speed(speed), type(type) {}

void Monster::update(float deltaTime) {}

void Monster::draw(sf::RenderWindow& window) {
    // std::cout << "[Monster::draw] appelé" << std::endl;
    window.draw(sprite);
}

void Monster::takeDamage(int amount) {
    health -= amount;
    if (health < 0) health = 0;
}

bool Monster::isDead() const {
    return health <= 0;
}

void Monster::setPosition(float x, float y) {
    sprite.setPosition(x, y);
}

sf::Vector2f Monster::getPosition() const {
    return sprite.getPosition();
}


int Monster::getHealth() const {
    return health;
}
void Monster::setHealth(int life){
    health = life;
}

int Monster::getDamage() const {
    return damage;
}

MonsterType Monster::getType() const {
    return type;
}
