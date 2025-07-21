#include "Player.hpp"
#include <iostream>
#include <cmath> // pour std::floor

sf::Texture Player::playerTexture;

Player::Player(int id, sf::Vector2f position) : id(id) {
    if (playerTexture.getSize().x == 0) { // Charge la texture une seule fois
        if (!playerTexture.loadFromFile("Assets/player.png")) {
            std::cerr << "Erreur lors du chargement de la texture du joueur\n";
        }
    }
    playerSprite.setTexture(playerTexture);

    playerSprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
    playerSprite.setScale(3.f, 3.f); // Scale important
    playerSprite.setOrigin(16.f, 30.f); // Origine au bas du sprite (centre bas)
    playerSprite.setPosition(position);

    debugOrigin.setRadius(3.f);
    debugOrigin.setFillColor(sf::Color::Green);
    debugOrigin.setOrigin(3.f, 3.f);
    debugOrigin.setPosition(playerSprite.getPosition());

    std::cout << "Position initiale player " << id << ": " << position.x << " " << position.y << std::endl;
    std::cout << "Player : " << id << " created" << std::endl;
}

sf::Vector2i Player::isometricToCartesian(float isoX, float isoY) {
    float halfTileWidth = TILE_WIDTH*SCALE / 2.f;
    float halfTileHeight = TILE_VISIBLE_HEIGHT*SCALE / 2.f;

    float x = (isoY / halfTileHeight + isoX / halfTileWidth) / 2.f;
    float y = (isoY / halfTileHeight - isoX / halfTileWidth) / 2.f;

    return { static_cast<int>(std::floor(x))+1, static_cast<int>(std::floor(y)) +1};
}

sf::Vector2f Player::cartesianToIsometric(int x, int y) {
    // Conversion inverse en tenant compte du scale et de la hauteur visible
    return {
        (x - y) * (TILE_WIDTH / 2.f) * SCALE,
        (x + y) * (TILE_VISIBLE_HEIGHT / 2.f) * SCALE
    };
}



sf::Vector2i Player::getTilePosition(sf::Vector2f pos) {
    

    // La position correspond au point "pied" du sprite grâce à l'origine
    return isometricToCartesian(pos.x, pos.y);
}

void Player::update() {
    debugOrigin.setPosition(playerSprite.getPosition());
    std::cout << "POS " << playerSprite.getPosition().x << " " << playerSprite.getPosition().y << std::endl;
    std::cout << "Tile " << getTilePosition(playerSprite.getPosition()).x << " " << getTilePosition(playerSprite.getPosition()).y << std::endl;

    if (playerSprite.getPosition() == sf::Vector2f(0.f, 720.f) && spawn) {
        spawn = false;
    }

    if (spawn) {
        playerSprite.setPosition(sf::Vector2f(0.f, 720.f));
    } else {
        sf::Vector2f current = playerSprite.getPosition();
        float lerpFactor = 0.2f;
        sf::Vector2f newPos = current + (targetPosition - current) * lerpFactor;
        setPositionLerp(newPos);
    }

    static int animCounter = 0;
    static int animFrame = 0;
    const int framesPerDir = 3;
    const int animMax = 16;

    int dirIndex = 0;
    if (!moves.empty()) {
        switch (moves.back()) {
            case MoveType::Down:      dirIndex = 0; break;
            case MoveType::Left:      dirIndex = 1; break;
            case MoveType::Right:     dirIndex = 2; break;
            case MoveType::Up:        dirIndex = 3; break;
            case MoveType::DownLeft:  dirIndex = 4; break;
            case MoveType::DownRight: dirIndex = 5; break;
            case MoveType::UpLeft:    dirIndex = 6; break;
            case MoveType::UpRight:   dirIndex = 7; break;
            default:                  dirIndex = 0; break;
        }
    }

    animCounter++;
    if (animCounter >= animMax) {
        animFrame = (animFrame + 1) % framesPerDir;
        animCounter = 0;
    }

    playerSprite.setTextureRect(sf::IntRect(animFrame * 32, dirIndex * 32, 32, 32));
}

void Player::render(sf::RenderWindow& window) {
    window.draw(playerSprite);
    window.draw(debugOrigin);
}

int Player::getId() const {
    return id;
}

void Player::setMoves(const std::vector<MoveType>& newMoves) {
    moves = newMoves;
}

void Player::setPositionLerp(sf::Vector2f pos) {
    targetPosition = pos;
}

sf::Vector2f Player::getPosition() const {
    return playerSprite.getPosition();
}

void Player::move(sf::Vector2f delta) {
    playerSprite.move(delta);
}

void Player::clearMoves() {
    moves.clear();
}

std::vector<MoveType> Player::getMoves() const {
    return moves;
}

bool Player::isColliding(sf::Vector2f nextPos, const ClientMap& map) {
    // Convertir la position du joueur en coordonnées de tuile isométriques
    sf::Vector2i tile = Player::getTilePosition(nextPos);

    // Affichage debug
    std::cout << "Checking collision at world (" << nextPos.x << ", " << nextPos.y 
              << ") => tile (" << tile.x << ", " << tile.y << ")\n";

    // Vérifier si la tuile est hors des limites de la carte
    if (tile.x < 0 || tile.y < 0 || tile.x >= map.getWidth() || tile.y >= map.getHeight()) {
        return true; // Hors de la carte => collision
    }

    // Vérifier si la tuile est bloquée dans la map
    std::cout<<map.isBlocked(tile.x, tile.y)<<std::endl;
    return map.isBlocked(tile.x, tile.y);
}

void Player::handleInput(const ClientMap& map) {
    sf::Vector2f oldPos = playerSprite.getPosition();
    sf::Vector2f movement(0.f, 0.f);
    moves.clear();

    bool up = sf::Keyboard::isKeyPressed(sf::Keyboard::Z) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up);
    bool down = sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Down);
    bool left = sf::Keyboard::isKeyPressed(sf::Keyboard::Q) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left);
    bool right = sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right);

    // Diagonales prioritaires
    if (up && right) {
        movement.y -= speed;
        movement.x += speed;
    } else if (up && left) {
        movement.y -= speed;
        movement.x -= speed;
    } else if (down && right) {
        movement.y += speed;
        movement.x += speed;
    } else if (down && left) {
        movement.y += speed;
        movement.x -= speed;
    } else {
        if (up)    movement.y -= speed;
        if (down)  movement.y += speed;
        if (left)  movement.x -= speed;
        if (right) movement.x += speed;
    }

    sf::Vector2f nextPos = oldPos + movement;
    if (!isColliding(nextPos, map)) {
        move(movement);

        sf::Vector2f newPos = playerSprite.getPosition();
        sf::Vector2f delta = newPos - oldPos;
        const float threshold = 0.1f;

        if (std::abs(delta.x) < threshold && std::abs(delta.y) < threshold) {
            // Pas de mouvement réel
            return;
        }

        if (delta.x > threshold && delta.y > threshold) {
            moves.push_back(MoveType::DownRight);
        } else if (delta.x < -threshold && delta.y > threshold) {
            moves.push_back(MoveType::DownLeft);
        } else if (delta.x > threshold && delta.y < -threshold) {
            moves.push_back(MoveType::UpRight);
        } else if (delta.x < -threshold && delta.y < -threshold) {
            moves.push_back(MoveType::UpLeft);
        } else if (delta.x > threshold) {
            moves.push_back(MoveType::Right);
        } else if (delta.x < -threshold) {
            moves.push_back(MoveType::Left);
        } else if (delta.y > threshold) {
            moves.push_back(MoveType::Down);
        } else if (delta.y < -threshold) {
            moves.push_back(MoveType::Up);
        }
    }
}
