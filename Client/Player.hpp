#pragma once
#include <SFML/Graphics.hpp>
#include "NetworkClient.hpp"
#include "../Network/MoveType.hpp"
#include "ClientMap.hpp"
#include <cmath>
#include <cmath>
#include "Constant.hpp"
class Player {
public:
    Player(int id, sf::Vector2f position);

    void update(); // logique du joueur
    void render(sf::RenderWindow& window); // affichage du joueur

    int getId() const;
    void setPositionLerp(sf::Vector2f pos);
    sf::Vector2f getPosition() const;
    void move(sf::Vector2f delta);
    void handleInput(const ClientMap& map);
    std::vector<MoveType> getMoves() const;
    void clearMoves();
    
    void setMoves(const std::vector<MoveType>& newMoves);
    sf::Vector2i isometricToCartesian(float isoX, float isoY);
    sf::Vector2f cartesianToIsometric(int x, int y);

    sf::Vector2i getTilePosition(sf::Vector2f pos);
    bool isColliding(sf::Vector2f nextPos, const ClientMap& map);
private:
    
    sf::Vector2f targetPosition; // Position cible pour l'interpolation
    int id;
    std::vector<MoveType> moves;
    static sf::Texture playerTexture;
    sf::Sprite playerSprite;
    sf::CircleShape  debugOrigin;
    float speed = 3.f;
    
    bool spawn = true; // Indique si le joueur est en spawn
    
    
};
