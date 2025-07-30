#include "NetworkClient.hpp"


NetworkClient::NetworkClient() {}

NetworkClient::~NetworkClient() {
    stop();
}

bool NetworkClient::start(const std::string& ip) {
    if (running) return false; // déjà en route

    running = true;
    networkThread = std::thread(&NetworkClient::networkThreadFunc, this, ip);
    return true;
}

void NetworkClient::stop() {
    if (!running) return;

    running = false;
    if (networkThread.joinable())
        networkThread.join();

    if (peer) {
        enet_peer_disconnect(peer, 0);
        peer = nullptr;
    }
    if (client) {
        enet_host_destroy(client);
        client = nullptr;
    }

    connected = false;
    enet_deinitialize();
}

void NetworkClient::networkThreadFunc(const std::string& ip) {
    if (enet_initialize() != 0) {
        std::cerr << "Failed to initialize ENet.\n";
        running = false;
        return;
    }
    atexit(enet_deinitialize);

    client = enet_host_create(nullptr, 1, 2, 0, 0);
    if (!client) {
        std::cerr << "Failed to create ENet client host.\n";
        running = false;
        return;
    }

    ENetAddress address;
    if (enet_address_set_host(&address, ip.c_str()) != 0) {
        std::cerr << "Invalid IP address.\n";
        running = false;
        enet_host_destroy(client);
        client = nullptr;
        return;
    }
    address.port = 1234;

    peer = enet_host_connect(client, &address, 2, 0);
    if (!peer) {
        std::cerr << "No available peers for initiating connection.\n";
        running = false;
        enet_host_destroy(client);
        client = nullptr;
        return;
    }

    ENetEvent event;
    if (enet_host_service(client, &event, 5000) > 0 && event.type == ENET_EVENT_TYPE_CONNECT) {
        std::cout << "Connected to server.\n";
        connected = true;

        // const char* msg = "Bonjour serveur !";
        // ENetPacket* packet = enet_packet_create(msg, strlen(msg) + 1, ENET_PACKET_FLAG_RELIABLE);
        // enet_peer_send(peer, 0, packet);
        // enet_host_flush(client);
    } else {
        std::cerr << "Connection to server failed.\n";
        enet_peer_reset(peer);
        running = false;
        enet_host_destroy(client);
        client = nullptr;
        return;
    }

    while (running) {
        while (enet_host_service(client, &event, 100) > 0) {
            if (event.type == ENET_EVENT_TYPE_RECEIVE) {
                const uint8_t* data = event.packet->data;
                size_t size = event.packet->dataLength;
            
                PacketType type = getPacketType(data, size);

                
                switch(type) {
                    
                    case PacketType::IdPacket:{
                        
                        std::optional<int> id = decodeIdPacket(data, size);
                        if (id.has_value()) {
                            std::cout << "ID recu: " << id.value() << std::endl;
                            onIdReceived(id.value());
                        } else {
                            std::cout << "Erreur décodage ID" << std::endl;
                        }
                        break;
                    }  
                    case PacketType::StartGame:{
                        
                        std::optional<int> nbrePlayer = decodeStartGamePacket(data, size);// peut utilisé decodeIdPacket car meme structure de serialization
                        if (nbrePlayer.has_value()) {
                            std::cout << "Nbre Player " << nbrePlayer.value() << std::endl;
                            onStartGameReceived(nbrePlayer.value());
                        } else {
                            std::cout << "Erreur décodage ID" << std::endl;
                        }
                        break;
                    }  
                    case PacketType::Map:{
                        std::cout << "Map data received in Packet.\n";
                        std::vector<uint8_t> buffer(data, data + size);
                        // for(const auto& byte : buffer) {
                        //     std::cout << static_cast<int>(byte) << " ";
                        // }
                        std::vector<std::vector<Cell>> mapData = decodeMapDataPacket(buffer);
                        
                        
                        
                        if (!mapData.empty()) {
                            onMapReceived(mapData);
                        } else {
                            std::cout << "Erreur décodage Map" << std::endl;
                        }
                        break;
                    }  
                    case PacketType::PlayerPosition:{
                        // std::cout << "Player Position data in Packet.\n";
                        
                        std::optional<std::pair<uint8_t, sf::Vector2f>> position = decodePositionPacket(data, size);
                        
                        if (position.has_value()) {
                            // std::cout << "Player ID: " << static_cast<int>(position->first) 
                            //           << ", Position: (" << position->second.x << ", " << position->second.y << ")\n";
                            onPositionReceived(static_cast<int>(position->first),position->second);    
                        } else {
                            std::cout << "Erreur décodage Position" << std::endl;
                        }

                        break;
                    }  
                    case PacketType::INVENTORY_SYNC:{
                        std::optional<Inventory> inventory = decodeInventorySyncPacket(data, size);
                        if (inventory.has_value()) {
                            
                            onInventorySyncReceived(inventory.value());
                            
                        } else {
                            std::cout << "Erreur décodage INVENTORY_SYNC" << std::endl;
                        }
                        break;
                    }
                    case PacketType::MapUpdate:{
                        auto decoded = decodeMapUpdatePacket(data, size);
                        if (decoded) {
                            
                            auto [x, y, updatedCell] = *decoded;
                            // for(const auto& tile : updatedCell.tiles) {
                            //     std::cout << "Tile type: " << static_cast<int>(tile.type) 
                            //               << ", Walkable: " << tile.isWalkable 
                            //               << ", HP: " << tile.hp << "\n";
                            // }
                            onUpdateMapReceived(std::make_tuple(x, y, updatedCell));
                          
                        }
                        break;
                    }
                    case PacketType::GamePhase:{
                        auto decoded = decodePhasePacket(data, size);
                        if (decoded) {
                            GamePhase phase = *decoded;
                            onGamePhaseReceived(phase);
                            std::cout << "Game phase received: " << (phase == GamePhase::Day ? "Day" : "Night") << std::endl;
                            // Traitez la phase du jeu ici
                        } else {
                            std::cout << "Erreur décodage GamePhase" << std::endl;
                          
                        }
                        break;
                    }
                    case PacketType::MonsterData: {
                        
                        auto decoded = decodeMonsterPacket(data, size);
                        
                        if (!decoded.empty()) {
                            
                            // std::cout << "Monsters data received: " << decoded.size() << " monsters.\n";
                            // // Ici tu peux utiliser decoded, ex :
                            
                            
                            onMonstersReceived(std::move(decoded));
                            
                        } else {
                            std::cout << "Erreur décodage Monster" << std::endl;
                        }
                        break;
                }
                    default: {
                        std::string message(reinterpret_cast<const char*>(data), size);
                        std::cout << "Message reçu: " << message << std::endl;
                        std::lock_guard<std::mutex> lock(queueMutex);
                        messageQueue.push(message);
                        break;
                    }
                    
                }

                
                // {
                //     std::lock_guard<std::mutex> lock(queueMutex);
                //     messageQueue.push(message);
                // }
                enet_packet_destroy(event.packet);
            } else if (event.type == ENET_EVENT_TYPE_DISCONNECT) {
                std::cout << "Disconnected from server.\n";
                running = false;
                connected = false;
                break;
            }
        }
    }

    enet_host_destroy(client);
    client = nullptr;
    connected = false;
    running = false;
}
void NetworkClient::sendReliable(const std::vector<uint8_t>& data) {
    if (!connected || !peer) return;

    ENetPacket* packet = enet_packet_create(data.data(), data.size(), ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(peer, 0, packet);
    enet_host_flush(client);
}
void NetworkClient::processIncomingMessages(std::function<void(const std::string&)> handler) {
    std::lock_guard<std::mutex> lock(queueMutex);
    while (!messageQueue.empty()) {
        handler(messageQueue.front());
        messageQueue.pop();
    }
}
