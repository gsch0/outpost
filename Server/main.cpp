#include "NetworkServer.hpp"
#include <iostream>
int main() {
    NetworkServer server;
    if (!server.start(1234)) {
        return EXIT_FAILURE;
    }

    server.onGameStart = [&]() {
        
        std::cout<<"DADADADA"<<std::endl;
    };
    while (true) {
        server.pollEvents();
        
    }

    return 0;
}
