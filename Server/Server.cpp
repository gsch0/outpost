#include <enet/enet.h>
#include <iostream>
#include <map>
#include "../Network/PacketUtils.hpp"
struct PlayerInfo {
    int id;
    ENetPeer* peer;
};



std::map<ENetPeer*, PlayerInfo> connectedPlayers;
int nextPlayerId = 1;

int main() {
    if (enet_initialize() != 0) {
        std::cerr << "Failed to initialize ENet.\n";
        return EXIT_FAILURE;
    }
    atexit(enet_deinitialize);

    ENetAddress address;
    ENetHost* server;

    address.host = ENET_HOST_ANY; // écoute sur toutes les interfaces
    address.port = 1234;

    server = enet_host_create(&address, 32, 2, 0, 0);
    if (!server) {
        std::cerr << "Failed to create ENet server host.\n";
        return EXIT_FAILURE;
    }

    std::cout << "Server started, waiting for clients...\n";

    ENetEvent event;
    while (true) {
        while (enet_host_service(server, &event, 1000) > 0) {
            switch (event.type) {
                case ENET_EVENT_TYPE_CONNECT: {
                    PlayerInfo info;
                    info.id = nextPlayerId++;
                    info.peer = event.peer;
                    

                    auto packetData = createIdPacket(info.id);
                    ENetPacket* packet = enet_packet_create(packetData.data(), packetData.size(), ENET_PACKET_FLAG_RELIABLE);
                    enet_peer_send(event.peer, 0, packet);
 
                    std::cout << "Nouveau joueur connecté avec ID " << info.id << "\n";
                    connectedPlayers[event.peer] = info;
                    break;
                }

                case ENET_EVENT_TYPE_RECEIVE: {
                    std::cout << "Received packet: " << (char*)event.packet->data << "\n";

                    // const char* response = "Message reçu";
                    // ENetPacket* packet = enet_packet_create(response,
                    //     strlen(response) + 1, ENET_PACKET_FLAG_RELIABLE);
                    // enet_peer_send(event.peer, 0, packet);

                    // enet_packet_destroy(event.packet);
                    break;
                }

                case ENET_EVENT_TYPE_DISCONNECT: {
                    std::cout << "Client disconnected.\n";
                    connectedPlayers.erase(event.peer); // <-- aussi à faire !
                    event.peer->data = nullptr;
                    break;
                }

                default:
                    break;
            }

        }
    }

    enet_host_destroy(server);
    return 0;
}
