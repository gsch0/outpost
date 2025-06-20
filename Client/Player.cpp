#include "Player.hpp"
#include <iostream>
#include "../Network/MoveType.hpp"



Player::Player(int id, sf::Vector2f position) : id(id) {
    shape.setRadius(20.f);

    if (id == 1) {
        shape.setFillColor(sf::Color::Green);
        shape.setPosition(position);  // joueur principal
    } else {
        shape.setFillColor(sf::Color::Red);
        shape.setPosition(position + sf::Vector2f(30.f, 0.f));  // décalage horizontal
    }

    

    // Configuration du texte
    // idText.setFont(fontText);
    // idText.setString(std::to_string(id));
    // idText.setCharacterSize(18);
    // idText.setFillColor(sf::Color::White);

    // // Positionner le texte au-dessus du cercle
    // sf::Vector2f shapePos = shape.getPosition();
    // idText.setPosition(shapePos.x + shape.getRadius() - 6.f, shapePos.y - 22.f);
    
    std::cout << "Player : " << id << " created" << std::endl;
}

void Player::update() {
    // logique ici si nécessaire
}

void Player::render(sf::RenderWindow& window) {
    window.draw(shape);
}

int Player::getId() const {
    return id;
}

void Player::setPosition(sf::Vector2f pos) {
    shape.setPosition(pos);
}

sf::Vector2f Player::getPosition() const {
    return shape.getPosition();
}
void Player::move(sf::Vector2f delta) {
    shape.move(delta);
    // for (auto move : moves) {
        //     switch (move) {
        //         case MoveType::Up: std::cout << "Up"; break;
        //         case MoveType::Down: std::cout << "Down"; break;
        //         case MoveType::Left: std::cout << "Left"; break;
        //         case MoveType::Right: std::cout << "Right"; break;
        //         case MoveType::None: std::cout << "None"; break;
        //         default: std::cout << "Unknown"; break;
        //     }
        //     std::cout << std::endl;
        // }
}
void Player::clearMoves(){
    moves.clear();
}
std::vector<MoveType> Player::getMoves() const{
    return moves;
}
void Player::handleInput() {
    sf::Vector2f movement(0.f, 0.f);
    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
        movement.y -= speed;
        moves.push_back(MoveType::Up);
        
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
        movement.y += speed;
        moves.push_back(MoveType::Down);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        movement.x -= speed;
        moves.push_back(MoveType::Left);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        movement.x += speed;
        moves.push_back(MoveType::Right);
    }
    
    

    move(movement);
}