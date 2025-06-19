#include <SFML/Graphics.hpp>
#include <atomic>
#include <iostream>
#include "ConnectScreen.hpp"
#include "GameScreen.hpp"
#include "NetworkClient.hpp"

int main() {
    std::atomic<bool> networkRunning(false);
    GameState currentState = GameState::Connect;

    sf::RenderWindow window(sf::VideoMode(600, 200), "Connexion Serveur ENet");
    window.setFramerateLimit(60);

    ConnectScreen connectScreen(window);
    GameScreen* gameScreen = nullptr;

    NetworkClient networkClient;
    //CALLBACK
    networkClient.onIdReceived = [&](int id) {
        gameScreen->setPlayerId(id);
    };


    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (currentState == GameState::Connect) {
                connectScreen.handleEvent(event);
            } else if (currentState == GameState::InGame && gameScreen) {
                gameScreen->handleEvent(event);
            }
        }

        if (currentState == GameState::Connect && connectScreen.isConnectRequested()) {
            std::string ip = connectScreen.getIp();
            if (networkClient.start(ip)) {
                networkRunning = true;
                currentState = GameState::InGame;
            } else {
                std::cerr << "Impossible de démarrer la connexion réseau\n";
                // Optionnel: retourner à Connect ou autre gestion d'erreur
            }
            connectScreen.resetConnectRequest();
        }

        if (networkRunning && networkClient.isConnected()) {
            networkClient.processIncomingMessages([](const std::string& msg) {
                std::cout << "Message reçu: " << msg << "\n";
                // Dispatch message to game logic here
            });
        }

        if (currentState == GameState::InGame && gameScreen == nullptr) {
            window.setSize(sf::Vector2u(800, 600));
            window.setTitle("In Game");
            gameScreen = new GameScreen(window, networkRunning, currentState);
        }

        window.clear();

        if (currentState == GameState::Connect) {
            connectScreen.update();
            connectScreen.render();
        } else if (currentState == GameState::InGame && gameScreen) {
            gameScreen->update();
            gameScreen->render();
        }

        
        window.display();
    }

    networkClient.stop();
    delete gameScreen;

    return 0;
}
