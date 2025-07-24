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

    server.onCollectReceived = [&](uint8_t playerId, sf::Vector2i tilePos,uint8_t itemId,ItemCategory categoryItem) {
    if (game) {
            game->handleCollect(playerId, tilePos,itemId,categoryItem);
        }
    };
    server.onCraftReceived = [&](uint8_t playerId, ItemId craftedItem) {
        game->handleCraft(playerId, craftedItem);
       
        
    };

    server.onPlaceTileReceived = [&](uint8_t playerId, sf::Vector2i tilePos, uint8_t itemId) {
        if (game) {
            game->handlePlaceTile(playerId, tilePos, itemId);
        }
    };
    while (true) {
        server.pollEvents();
        if (game){
            
        }
    }

    return 0;
}
