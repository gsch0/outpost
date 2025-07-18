#pragma once
#include <SFML/Graphics.hpp>
#include "NetworkClient.hpp"
#include "../Network/MoveType.hpp"




class Player {
public:
    Player(int id, sf::Vector2f position);

    void update(); // logique du joueur
    void render(sf::RenderWindow& window); // affichage du joueur

    int getId() const;
    void setPosition(sf::Vector2f pos,uint8_t localPlayer);
    sf::Vector2f getPosition() const;
    void move(sf::Vector2f delta);
    void handleInput();
    std::vector<MoveType> getMoves() const;
    void clearMoves();
    
private:
    

    int id;
    std::vector<MoveType> moves;
    static sf::Texture playerTexture;
    sf::Sprite playerSprite;
    float speed = 3.f;

    
    
};
