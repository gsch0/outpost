#pragma once
#include <optional>
#include <vector>
#include <SFML/Graphics.hpp>
#include <map>
#include "PlayerInfo.hpp"
#include <enet/enet.h>
#include "../Network/MoveType.hpp"
#include <iostream>

std::optional<sf::Vector2f> getPlayerPositionById(int id,std::map<ENetPeer*, PlayerInfo>& connectedPlayers);
void handleMovement(ENetPeer* peer, const std::vector<MoveType>& moves, std::map<ENetPeer*, PlayerInfo>& connectedPlayers);
