#pragma once
#include "../Network/PacketUtils.hpp"
#include "../Network/Cell.hpp"
#include <iostream>
#include <cstring>
#include <enet/enet.h>
#include <SFML/Graphics.hpp>
#include <string>
#include <thread>
#include <atomic>
#include <functional>
#include <mutex>
#include <queue>
#include <optional>
#include "../Network/Inventory.hpp"

class NetworkClient {
public:
    NetworkClient();
    ~NetworkClient();
    std::function<void(int)> onIdReceived;
    std::function<void(int)> onStartGameReceived;
    

    std::optional<std::vector<std::vector<Cell>>> pendingMap;
    std::function<void(std::vector<std::vector<Cell>>&)> onMapReceived;
    std::function<void(int id,const sf::Vector2f position)> onPositionReceived;
    std::function<void(const Inventory& inventory)> onInventorySyncReceived;
    std::function<void(GamePhase phase)> onGamePhaseReceived;
    std::function<void(std::vector<std::unique_ptr<Monster>>&&)> onMonstersReceived;


    std::function<void(const std::tuple<uint8_t, uint8_t, Cell>&)> onUpdateMapReceived;
    std::optional<Inventory> pendingInventory;
    
    bool start(const std::string& ip);
    void stop();

    bool isConnected() const { return connected; }
    void sendReliable(const std::vector<uint8_t>& data);
    void processIncomingMessages(std::function<void(const std::string&)> handler);

private:
    void networkThreadFunc(const std::string& ip);

    std::thread networkThread;
    std::atomic<bool> running{false};
    std::atomic<bool> connected{false};

    ENetHost* client = nullptr;
    ENetPeer* peer = nullptr;

    std::mutex queueMutex;
    std::queue<std::string> messageQueue;
};
