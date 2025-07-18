#include "Player.hpp"
#include <iostream>


sf::Texture Player::playerTexture;

Player::Player(int id, sf::Vector2f position) : id(id) {
    if (playerTexture.getSize().x == 0) { // Charge une seule fois
        if (!playerTexture.loadFromFile("Assets/player.png")) {
            std::cerr << "Erreur lors du chargement de la texture du joueur\n";
        }
    }
    playerSprite.setTexture(playerTexture);
    playerSprite.setTextureRect(sf::IntRect(0, 0, 32, 32)); // Choisis la frame du sprite
    playerSprite.setScale(3.f, 3.f);
    playerSprite.setPosition(position);

    std::cout << "Player : " << id << " created" << std::endl;
}


void Player::update() {
    // logique ici si nécessaire
}

void Player::render(sf::RenderWindow& window) {
    window.draw(playerSprite);
}

int Player::getId() const {
    return id;
}

void Player::setPosition(sf::Vector2f pos,uint8_t localPlayer) {
    sf::Vector2f oldPos = playerSprite.getPosition();
    sf::Vector2f delta = pos - oldPos;

    // Animation selon la direction du déplacement (avec diagonales)
    if (delta.x > 0 && delta.y < 0) {
        if(localPlayer == 1){
            playerSprite.setTextureRect(sf::IntRect(0, 7 * 32, 32, 32)); // Haut-Droite (ajoute cette frame dans ton spritesheet)

        }
        
    } else if (delta.x < 0 && delta.y < 0) {
        if(localPlayer == 1){
            playerSprite.setTextureRect(sf::IntRect(0, 6 * 32, 32, 32)); // Haut-Gauche

        }
    } else if (delta.x > 0 && delta.y > 0) {
        if(localPlayer == 1){
            playerSprite.setTextureRect(sf::IntRect(0, 5 * 32, 32, 32)); // Haut-Gauche

        }
    } else if (delta.x < 0 && delta.y > 0) {
        if(localPlayer == 1){
            playerSprite.setTextureRect(sf::IntRect(0, 4 * 32, 32, 32)); // Haut-Gauche

        }
    } else if (std::abs(delta.x) > std::abs(delta.y)) {
        if (delta.x > 0)
            if(localPlayer == 1){
                playerSprite.setTextureRect(sf::IntRect(0, 2 * 32, 32, 32)); // Haut-Gauche

            }
            
        else if (delta.x < 0)
            if(localPlayer == 1){
                playerSprite.setTextureRect(sf::IntRect(0, 1 * 32, 32, 32)); // Haut-Gauche

            }
    } else if (delta.y != 0) {
        if (delta.y > 0)
            if(localPlayer == 1){
                playerSprite.setTextureRect(sf::IntRect(0, 0* 32, 32, 32)); // Haut-Gauche

            }
        else
            if(localPlayer == 1){
                playerSprite.setTextureRect(sf::IntRect(0, 3 * 32, 32, 32)); // Haut-Gauche

            }
    }
    playerSprite.setPosition(pos);
}

sf::Vector2f Player::getPosition() const {
    return playerSprite.getPosition();
}

void Player::move(sf::Vector2f delta) {
    playerSprite.move(delta);
    
}
void Player::clearMoves(){
    moves.clear();
}
std::vector<MoveType> Player::getMoves() const{
    return moves;
}


void Player::handleInput() {
    sf::Vector2f movement(0.f, 0.f);

    bool up = sf::Keyboard::isKeyPressed(sf::Keyboard::Z) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up);
    bool down = sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Down);
    bool left = sf::Keyboard::isKeyPressed(sf::Keyboard::Q) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left);
    bool right = sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right);

    // Diagonales prioritaires
    if (up && right) {
        //playerSprite.setTextureRect(sf::IntRect(0, 7 * 32, 32, 32)); // Haut-Droite
        movement.y -= speed;
        movement.x += speed;
        
        moves.push_back(MoveType::UpRight); // ou MoveType::UpRight si tu veux
    } else if (up && left) {
        //playerSprite.setTextureRect(sf::IntRect(0, 6 * 32, 32, 32)); // Haut-Gauche
        movement.y -= speed;
        movement.x -= speed;
        moves.push_back(MoveType::UpLeft); // ou MoveType::UpLeft
    } else if (down && right) {
        //playerSprite.setTextureRect(sf::IntRect(0, 5 * 32, 32, 32)); // Bas-Droite
        movement.y += speed;
        movement.x += speed;
        moves.push_back(MoveType::DownRight); // ou MoveType::DownRight
    } else if (down && left) {
        // playerSprite.setTextureRect(sf::IntRect(0, 4 * 32, 32, 32)); // Bas-Gauche
        movement.y += speed;
        movement.x -= speed;
        moves.push_back(MoveType::DownLeft); // ou MoveType::DownLeft
    } else {
        // Directions simples
        if (up) {
            // playerSprite.setTextureRect(sf::IntRect(0, 3 * 32, 32, 32));
            movement.y -= speed;
            moves.push_back(MoveType::Up);
        }
        if (down) {
            // playerSprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
            movement.y += speed;
            moves.push_back(MoveType::Down);
        }
        if (left) {
            // playerSprite.setTextureRect(sf::IntRect(0, 1 * 32, 32, 32));
            movement.x -= speed;
            moves.push_back(MoveType::Left);
        }
        if (right) {
            // playerSprite.setTextureRect(sf::IntRect(0, 2 * 32, 32, 32));
            movement.x += speed;
            moves.push_back(MoveType::Right);
        }
    }

    move(movement);
}