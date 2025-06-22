#pragma once
#include <SFML/Graphics.hpp>
#include <enet/enet.h>

struct PlayerInfo {
    int id;
    ENetPeer* peer;
    sf::Vector2f position = sf::Vector2f(300.f,300.f); // Position du joueur
};