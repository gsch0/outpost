#pragma once
#include "../Network/MoveType.hpp"
#include <SFML/Graphics.hpp>

#include <unordered_map>
#include <cstdint>
#include <string>
#include "ServerMap.hpp"
#include "NetworkServer.hpp"
#include <random>
#include "../Network/ItemId.hpp"
#include "../Network/PacketUtils.hpp"


#define TILE_WIDTH 32
#define TILE_HEIGHT 24
#define TILE_VISIBLE_HEIGHT 16
#define SCALE 3.f


struct Player {
    uint32_t id;
    std::string name;
    float x, y;
};


class Game {
public:
    Game(NetworkServer* server);
    
    void update(float deltaTime);
    void addPlayer(uint32_t id, const std::string& name);
    void removePlayer(uint32_t id);
    GamePhase getPhase() const;
    ServerMap& getMap() { return serverMap; }
    const ServerMap& getMap() const { return serverMap; }
    void handleCollect(uint8_t playerId, sf::Vector2i tilePos,uint8_t itemId,ItemCategory categoryItem);
    void handleCraft(uint8_t playerId, ItemId craftedItem);
    void handlePlaceTile(uint8_t playerId, sf::Vector2i tilePos, uint8_t itemId);
    sf::Vector2f cartesianToIsometric(int x, int y);
    void switchPhase();
    sf::Vector2i isometricToCartesian(float isoX, float isoY);
   
private:
    
    ServerMap serverMap; // Représentation de la carte du serveur
    GamePhase currentPhase;
    float phaseTimer; // temps restant dans la phase actuelle
    std::unordered_map<uint32_t, Player> players;
    NetworkServer* server;
    
};
