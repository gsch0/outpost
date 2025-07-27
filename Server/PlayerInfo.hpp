#pragma once
#include <SFML/Graphics.hpp>
#include <enet/enet.h>
#include "../Network/Inventory.hpp"

struct PlayerInfo {
    int id;
    ENetPeer* peer;
    sf::Vector2f position = sf::Vector2f(0.f,6000.f); // Position du joueur
    Inventory inventory; // Inventaire du joueur
};