#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <cstdint>
#include <memory>
enum class MonsterType : uint8_t {
    Zombie = 1,
    Goblin = 2,
    // ajoute d'autres types ici
};

class Monster {
protected:
    sf::Sprite sprite;
    sf::Texture texture;
    
    int health;
    int damage;
    float speed;
    MonsterType type;  // type de monstre

public:
    Monster(int health, int damage, float speed, MonsterType type);
    virtual ~Monster() = default;

    virtual void update(float deltaTime);
    virtual void draw(sf::RenderWindow& window) =0;
    virtual void takeDamage(int amount);
    virtual bool isDead() const;

    virtual void setPosition(float x, float y) =0;
    virtual sf::Vector2f getPosition() const =0;
    virtual std::unique_ptr<Monster> clone() const = 0;
    int getHealth() const;
    int getDamage() const;
    void setHealth(int life);
    MonsterType getType() const;  // getter du type
};
