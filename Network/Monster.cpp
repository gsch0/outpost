#include "Monster.hpp"
#include <iostream>

Monster::Monster(uint8_t id, const std::string& name, int health, int damage, float speed, MonsterType type)
    : id(id), name(name), health(health), damage(damage), speed(speed), type(type) {
    position = sf::Vector2f(0.f, 0.f);
    targetPosition = sf::Vector2f(0.f, 0.f);
}

void Monster::update(float deltaTime) {
    // Calcule la distance à parcourir
    sf::Vector2f direction = targetPosition - position;
    float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    
    if (distance > 1.0f) { // Seuil pour éviter les micro-mouvements
        // Normalise la direction
        direction /= distance;
        
        // Déplace selon la vitesse du monstre
        float moveDistance = speed * deltaTime;
        
        if (moveDistance >= distance) {
            // Arrivé à destination
            position = targetPosition;
        } else {
            // Déplace vers la cible
            position += direction * moveDistance;
        }
        
        sprite.setPosition(position);
    }
}


void Monster::setTargetPosition(sf::Vector2f pos) {
    targetPosition = pos;
}

void Monster::takeDamage(int amount) {
    health -= amount;
    if (health < 0) health = 0;
}

bool Monster::isDead() const {
    return health <= 0;
}

void Monster::setHealth(int life) {
    health = life;
}

int Monster::getHealth() const {
    return health;
}

int Monster::getDamage() const {
    return damage;
}

float Monster::getSpeed() const {
    return speed;
}

MonsterType Monster::getType() const {
    return type;
}

sf::Vector2f Monster::getPosition() const {
    return position;
}

void Monster::setPosition(float x, float y) {
    position = sf::Vector2f(x, y);
    targetPosition = position;
    sprite.setPosition(position);
}
