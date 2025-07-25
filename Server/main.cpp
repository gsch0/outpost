#include "NetworkServer.hpp"
#include "Game.hpp"
#include <chrono>
#include <iostream>
#include <memory>
#include <thread>
#include <atomic>

int main() {
    NetworkServer server;
    std::shared_ptr<Game> game;
    std::atomic<bool> running = true;

    if (!server.start(1234)) {
        return EXIT_FAILURE;
    }

    server.onGameStart = [&]() {
        std::cout << "DADADADA" << std::endl;
        game = std::make_shared<Game>(&server);
    };

    server.onCollectReceived = [&](uint8_t playerId, sf::Vector2i tilePos, uint8_t itemId, ItemCategory categoryItem) {
        if (game) {
            game->handleCollect(playerId, tilePos, itemId, categoryItem);
        }
    };

    server.onCraftReceived = [&](uint8_t playerId, ItemId craftedItem) {
        if (game) {
            game->handleCraft(playerId, craftedItem);
        }
    };

    server.onPlaceTileReceived = [&](uint8_t playerId, sf::Vector2i tilePos, uint8_t itemId) {
        if (game) {
            game->handlePlaceTile(playerId, tilePos, itemId);
        }
    };

    // 🔁 Lancer pollEvents() dans un thread séparé
    std::thread networkThread([&]() {
        while (running) {
            server.pollEvents();
        }
    });

    // 🎮 Boucle de mise à jour du jeu
    using clock = std::chrono::steady_clock;
    auto previous = clock::now();

    while (true) {
        auto now = clock::now();
        std::chrono::duration<float> elapsed = now - previous;
        previous = now;

        float deltaTime = elapsed.count(); // en secondes

        if (game) {
            game->update(deltaTime);
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16)); // ≈ 60 FPS
    }

    // En théorie, si on sortait de la boucle (actuellement infinie)
    running = false;
    networkThread.join();

    return 0;
}
