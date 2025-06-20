#pragma once
#include <SFML/Graphics.hpp>
#include "NetworkClient.hpp"
#include "../Network/PacketUtils.hpp"

enum class MoveType : uint8_t {
    None = 0,
    Up=1,
    Right=2,
    Down =3,
    Left=4,
};


class Player {
public:
    Player(int id, sf::Vector2f position);

    void update(); // logique du joueur
    void render(sf::RenderWindow& window); // affichage du joueur

    int getId() const;
    void setPosition(sf::Vector2f pos);
    sf::Vector2f getPosition() const;
    void move(sf::Vector2f delta);
    void handleInput();
    std::vector<MoveType> getMoves() const;
    void clearMoves();
private:
    int id;
    std::vector<MoveType> moves;
    sf::CircleShape shape;
    float speed = 5.f;
    
};
