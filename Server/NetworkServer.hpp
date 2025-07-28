#pragma once

#include <enet/enet.h>
#include <map>
#include "../Network/PacketUtils.hpp"
#include <functional>
#include "../Network/MoveType.hpp"
#include <SFML/Graphics.hpp>
#include "HandleMovement.hpp"
#include "../Network/Inventory.hpp"

// struct PlayerInfo {
//     int id;
//     ENetPeer* peer;
//     sf::Vector2f position = sf::Vector2f(200.f,200.f); // Position du joueur
// };
#include "PlayerInfo.hpp"
class NetworkServer {
public:
    NetworkServer();
    ~NetworkServer();

    bool start(uint16_t port = 1234);
    void pollEvents();
    void sendToPlayer(uint8_t playerId, const std::vector<uint8_t>& data);
    void broadcast(const std::vector<uint8_t>& data, enet_uint8 channel = 0, enet_uint32 flags = ENET_PACKET_FLAG_RELIABLE);
    std::function<void()> onGameStart;
    std::function<void(uint8_t playerId,ItemId craftedItem)>onCraftReceived;
    std::function<void(uint8_t playerId, sf::Vector2i tilePos,uint8_t itemId,ItemCategory categoryItem)> onCollectReceived;
    std::function<void(uint8_t playerId,sf::Vector2i tilePos, uint8_t itemId)>onPlaceTileReceived;
    void stop();
    void sendMap(const std::vector<std::vector<Cell>>& map) ;
    void setMap(const std::vector<std::vector<Cell>>& mapData); // Nouvelle méthode
    PlayerInfo& getPlayerInfo(uint8_t playerId);
    const std::map<int, PlayerInfo>& getPlayersById() const { return playersById; }
    std::map<int, PlayerInfo>& getPlayersById() { return playersById; }

private:
    ENetHost* server = nullptr;
    std::map<ENetPeer*, PlayerInfo> connectedPlayers;
    int nextPlayerId = 1;
    std::map<int, PlayerInfo> playersById;
    std::vector<std::vector<Cell>> currentMap; // Stockage de la map actuelle
    void handleConnect(ENetPeer* peer);
    void handleReceive(ENetPeer* peer, ENetPacket* packet);
    void handleDisconnect(ENetPeer* peer);
};
