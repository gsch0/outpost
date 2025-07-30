#pragma once

#include <string>
#include <memory>
#include <SFML/Graphics.hpp>
#include "MoveType.hpp"  // Enum MonsterType
#include <cmath>
class Monster {
protected:
    std::string name;
    int health;
    int damage;
    float speed;
    MonsterType type;
    sf::Sprite sprite;

    sf::Vector2f position;
    sf::Vector2f targetPosition;
    uint8_t id;

public:
    Monster(uint8_t id, const std::string& name, int health, int damage, float speed, MonsterType type);

    virtual ~Monster() = default;

    int getId() const { return id; }
    const std::string& getName() const { return name; }
    int getHealth() const;
    int getDamage() const;
    float getSpeed() const;
    MonsterType getType() const;
    bool isDead() const;
    void setHealth(int life);
    void setId(uint8_t id) { this->id = id; }
    void takeDamage(int amount);

    virtual sf::Vector2f getPosition() const;
    virtual void setPosition(float x, float y);
    virtual void setTargetPosition(sf::Vector2f pos);
    virtual void update(float deltaTime);
    virtual void draw(sf::RenderWindow& window) = 0;
    virtual std::unique_ptr<Monster> clone() const = 0;
};
