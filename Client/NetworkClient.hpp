#pragma once
#include <string>
#include <thread>
#include <atomic>
#include <functional>
#include <mutex>
#include <queue>
#include <enet/enet.h>
#include <optional>
#include "../Network/PacketUtils.hpp"

class NetworkClient {
public:
    NetworkClient();
    ~NetworkClient();
    std::function<void(int)> onIdReceived;
    std::function<void(int)> onStartGameReceived;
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
