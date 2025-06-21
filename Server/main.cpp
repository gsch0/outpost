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
    while (true) {
        server.pollEvents();
        if (game){
            
        }
    }

    return 0;
}
