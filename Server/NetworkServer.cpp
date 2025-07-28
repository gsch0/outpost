#include "NetworkServer.hpp"
#include <iostream>

NetworkServer::NetworkServer() {
    if (enet_initialize() != 0) {
        std::cerr << "Failed to initialize ENet.\n";
        std::exit(EXIT_FAILURE);
    }
    atexit(enet_deinitialize);
}

NetworkServer::~NetworkServer() {
    stop();
}

bool NetworkServer::start(uint16_t port) {
    ENetAddress address;
    address.host = ENET_HOST_ANY;
    address.port = port;

    server = enet_host_create(&address, 32, 2, 0, 0);
    if (!server) {
        std::cerr << "Failed to create ENet server host.\n";
        return false;
    }

    std::cout << "Server started on port " << port << ". Waiting for clients...\n";
    return true;
}

void NetworkServer::pollEvents() {
    ENetEvent event;
    while (enet_host_service(server, &event, 1000) > 0) {
        switch (event.type) {
            case ENET_EVENT_TYPE_CONNECT:
                handleConnect(event.peer);
                break;
            case ENET_EVENT_TYPE_RECEIVE:
                handleReceive(event.peer, event.packet);
                break;
            case ENET_EVENT_TYPE_DISCONNECT:
                handleDisconnect(event.peer);
                break;
            default:
                break;
        }
    }
}

void NetworkServer::broadcast(const std::vector<uint8_t>& data, enet_uint8 channel, enet_uint32 flags) {
    ENetPacket* packet = enet_packet_create(data.data(), data.size(), flags);
    
    for (const auto& pair : connectedPlayers) {
        enet_peer_send(pair.first, channel, enet_packet_create(data.data(), data.size(), flags));
    }
}
void NetworkServer::sendToPlayer(uint8_t playerId, const std::vector<uint8_t>& data) {
    auto it = playersById.find(playerId);
    
    for (const auto& [id, info] : playersById) {
        std::cout << id << " ";
    }
    if (it != playersById.end()) {
        ENetPeer* peer = it->second.peer;
        if (peer) {
            ENetPacket* enetPacket = enet_packet_create(data.data(), data.size(), ENET_PACKET_FLAG_RELIABLE);
            enet_peer_send(peer, 0, enetPacket);
        } else {
            std::cerr << "Peer not found for player ID: " << static_cast<int>(playerId) << "\n";
        }
    } else {
        std::cerr << "Player ID not found: " << static_cast<int>(playerId) << "\n";
    }
}

void NetworkServer::sendMap(const std::vector<std::vector<Cell>>& map) {
    if (map.empty() || map[0].empty()) {
        std::cout << "Cannot send empty map to clients.\n";
        return;
    }
    std::cout << map.size() << "x" << map[0].size() << " map sent to clients.\n";
    auto packet = createMapdataPacket(map);
    broadcast(packet);
}

void NetworkServer::setMap(const std::vector<std::vector<Cell>>& mapData) {
    currentMap = mapData;
    std::cout << "Map set in NetworkServer: " << currentMap.size() << "x" << 
                 (currentMap.empty() ? 0 : currentMap[0].size()) << "\n";
    
    // Debug: afficher quelques cellules pour vérifier
    if (!currentMap.empty() && !currentMap[0].empty()) {
        std::cout << "Sample cells: ";
        for (int i = 0; i < std::min(3, static_cast<int>(currentMap.size())); ++i) {
            for (int j = 0; j < std::min(3, static_cast<int>(currentMap[0].size())); ++j) {
                const auto& cell = currentMap[i][j];
                if (!cell.tiles.empty()) {
                    std::cout << "(" << i << "," << j << "):" << static_cast<int>(cell.tiles[0].type) << " ";
                }
            }
        }
        std::cout << "\n";
    }
}


void NetworkServer::stop() {
    if (server) {
        enet_host_destroy(server);
        server = nullptr;
    }
}

void NetworkServer::handleConnect(ENetPeer* peer) {
    PlayerInfo info;
    info.id = nextPlayerId++;
    info.peer = peer;
    info.inventory= Inventory(); // Initialize inventory for the new player
    connectedPlayers[peer] = info;
    playersById[info.id] = connectedPlayers[peer];

    auto packetData = createIdPacket(info.id);
    ENetPacket* packet = enet_packet_create(packetData.data(), packetData.size(), ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(peer, 0, packet);

    // Envoie automatiquement la map au nouveau client
    if (!currentMap.empty() && !currentMap[0].empty()) {
        std::cout << "Sending map to new client (ID " << info.id << ") - Map size: " 
                  << currentMap.size() << "x" << currentMap[0].size() << "\n";
        auto mapPacket = createMapdataPacket(currentMap);
        std::cout << "Map packet size: " << mapPacket.size() << " bytes\n";
        ENetPacket* mapEnetPacket = enet_packet_create(mapPacket.data(), mapPacket.size(), ENET_PACKET_FLAG_RELIABLE);
        enet_peer_send(peer, 0, mapEnetPacket);
        std::cout << "Map packet sent to client ID " << info.id << "\n";
    } else {
        std::cout << "WARNING: No map available to send to new client (ID " << info.id << ")\n";
        std::cout << "Current map empty: " << currentMap.empty() << 
                     ", First row empty: " << (currentMap.empty() ? true : currentMap[0].empty()) << "\n";
    }

    std::cout << "New player connected with ID " << info.id << "\n";
}

void NetworkServer::handleReceive(ENetPeer* peer, ENetPacket* packet) {
    const uint8_t* data = packet->data;
    size_t size = packet->dataLength;

    PacketType type = getPacketType(data, size);
    switch (type) {
        case PacketType::StartGame:{
            std::cout << ">> StartGame recu du client ID " << connectedPlayers[peer].id << "\n";

            auto packet = createStartGamePacket(connectedPlayers.size());  
            broadcast(packet);

            
            
            std::cout<<"GAME START"<<std::endl;
            std::cout << "Nombre de joueurs connectés : " << nextPlayerId << "\n";
            for(int i = 1; i < nextPlayerId-1; ++i) {
                

                auto pos = getPlayerPositionById(i, connectedPlayers);
                if (pos.has_value()) {
                    
                    auto positionPacket = createPositionPacket(static_cast<uint8_t>(i), pos.value());
                    
                    broadcast(positionPacket);

                    

                    
                }
            }
            onGameStart();
            
            auto inventoryPacket = createInventorySyncPacket(connectedPlayers[peer].inventory);
            broadcast(inventoryPacket);
            break;
        }
        case PacketType::Movement:{
            
            auto result = decodeMovesPacket(data, size);
            if (result) {
                uint8_t playerId = result->first;
                const std::vector<MoveType>& moves = result->second;

                // Traitement des mouvements reçus
                // std::cout << "Mouvements du joueur " << (int)playerId << " : ";
                // for (MoveType move : moves) {
                //     std::cout << static_cast<int>(move) << " ";
                // }
                handleMovement(peer, moves, connectedPlayers);
                auto pos = getPlayerPositionById((int)playerId,connectedPlayers);
                if (pos.has_value()) {
                    // std::cout << "Position: x=" << pos->x << ", y=" << pos->y << std::endl;
                    auto packet = createPositionPacket(playerId, pos.value());
                    broadcast(packet);
                } else {
                    std::cout << "Player not found." << std::endl;
                }
                

                // std::cout << std::endl;
            } else {
                std::cout << "Paquet de mouvements invalide ou corrompu !" << std::endl;
            }
            break;
        }
        case PacketType::Collect: {
            auto result = decodeCollectPacket(data, size);
            if (result) {
                uint8_t playerId = result->playerId;
                sf::Vector2i tilePos = result->tilePos;
                uint8_t itemId = result->itemUsed.id;
                ItemCategory category = result->itemUsed.category;
                if (onCollectReceived) {
                    onCollectReceived(playerId, tilePos,itemId,category);
                }
            }

            break;
        }
        case PacketType::Craft: {
            auto result = decodeCraftPacket(data, size);
            if (result) {
                uint8_t playerId = result->first;
                ItemId craftedItem = result->second;
                // std::cout << "Craft request from player ID: " << static_cast<int>(playerId)
                //         << ", wants to craft item ID: " << static_cast<int>(craftedItem) << std::endl;
                
                onCraftReceived(playerId, craftedItem);    
                // Tu peux ici ajouter la logique pour vérifier si le joueur a les bons ingrédients,
                // et mettre à jour son inventaire en conséquence.
            }
            break;
        }
        case PacketType::InventoryMove: {
            auto result = decodeInventoryMovePacket(data, size);
            if (result) {
                uint8_t playerId = result->first;
                size_t fromIndex = result->second.first;
                size_t toIndex = result->second.second;
                // std::cout << "Inventory move request from player ID: " << static_cast<int>(playerId)
                //           << ", moving item from index " << fromIndex << " to index " << toIndex << std::endl;
                
                auto& playerInfo = getPlayerInfo(playerId);
                Inventory& inventory = playerInfo.inventory;
                inventory.moveItem(fromIndex, toIndex);
                

                auto inventoryPacket = createInventorySyncPacket(playerInfo.inventory);
                sendToPlayer(playerId, inventoryPacket);

            }
            break;
        }
        case PacketType::PlaceTile: {
            auto result = decodePlaceTilePacket(data, size);
            if (result) {
                uint8_t playerId = result->first;
                sf::Vector2i tilePos = result->second;
                uint8_t itemId = data[2]; // ID de l'item à placer
                // Appelle le callback pour déléguer la logique à `Game`
                if (onPlaceTileReceived) {
                    onPlaceTileReceived(playerId, tilePos,itemId);
                }
            }
            break;
        }
        case PacketType::RequestMap: {
            std::cout << "Client (ID " << connectedPlayers[peer].id << ") requested map\n";
            if (!currentMap.empty() && !currentMap[0].empty()) {
                auto mapPacket = createMapdataPacket(currentMap);
                ENetPacket* mapEnetPacket = enet_packet_create(mapPacket.data(), mapPacket.size(), ENET_PACKET_FLAG_RELIABLE);
                enet_peer_send(peer, 0, mapEnetPacket);
                std::cout << "Map sent to requesting client\n";
            } else {
                std::cout << "No map available to send\n";
            }
            break;
        }
        default:{
            std::cout << ">> Paquet inconnu reçu (type: " << static_cast<int>(type) << ")\n";
            break;
        }
    }

    enet_packet_destroy(packet);
}

PlayerInfo& NetworkServer::getPlayerInfo(uint8_t playerId) {
    for (auto& [peer, player] : connectedPlayers) {
        if (player.id == playerId) {
            return player;
        }
    }
    throw std::runtime_error("Player not found");
}

void NetworkServer::handleDisconnect(ENetPeer* peer) {
    std::cout << "Client disconnected (ID " << connectedPlayers[peer].id << ").\n";
    connectedPlayers.erase(peer);
    peer->data = nullptr;
}
