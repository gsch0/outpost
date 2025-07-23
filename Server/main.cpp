#include "NetworkServer.hpp"
#include "Game.hpp"

#include <iostream>
#include <memory>
#include <thread>
int main() {
    NetworkServer server;
    std::shared_ptr<Game> game;
    if (!server.start(1234)) {
        return EXIT_FAILURE;
    }

    server.onGameStart = [&]() {
        
        std::cout<<"DADADADA"<<std::endl;
        game = std::make_shared<Game>(&server);
       
        
    };

    server.onCollectReceived = [&](uint8_t playerId, sf::Vector2i tilePos) {
    if (game) {
            game->handleCollect(playerId, tilePos);
        }
    };
    server.onCraftReceived = [&](uint8_t playerId, ItemId craftedItem) {
        std::cout<<"CAAAAAAAAAAAAAA";
        game->handleCraft(playerId, craftedItem);
       
        
    };


    while (true) {
        server.pollEvents();
        if (game){
            
        }
    }

    return 0;
}
