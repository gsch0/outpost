#include <SFML/Graphics.hpp>
#include <atomic>
#include <iostream>
#include "ConnectScreen.hpp"
#include "LobbyScreen.hpp"
#include "NetworkClient.hpp"
#include "GameScreen.hpp"
#include <vector>


int main() {
    std::atomic<bool> networkRunning(false);
    GameState currentState = GameState::Connect;

    sf::RenderWindow window(sf::VideoMode(800, 600), "Connexion Serveur ENet");
    window.setFramerateLimit(60);

    ConnectScreen connectScreen(window);
    LobbyScreen* lobbyScreen = nullptr;
    GameScreen* gameScreen = nullptr;

    NetworkClient networkClient;
    std::optional<Inventory> pendingInventory;
    int nbPlayer =0;
    //CALLBACK
    networkClient.onIdReceived = [&](int id) {
        
        lobbyScreen->setPlayerId(id);
    };
    networkClient.onStartGameReceived = [&](int nbrePlayer) {
        currentState = GameState::InGame;
        std::cout<<"startgame"<<std::endl;
        nbPlayer =nbrePlayer;
        
    };
    networkClient.onMapReceived = [&](std::vector<std::vector<Cell>>& map) {
        if (gameScreen) {
            std::cout << "Load map...\n";
            gameScreen->loadMap(map);
            
        } else {
            std::cout << "Pending map...\n";
            networkClient.pendingMap = map; // en attente
        }
    };
    networkClient.onPositionReceived = [&](int id, const sf::Vector2f position) {
        if (gameScreen) {
            gameScreen->updatePlayerPosition(id, position);
        }
    };

    networkClient.onInventorySyncReceived = [&](const Inventory& inventory) {
        if (gameScreen) {
            gameScreen->getLocalPlayer()->setInventory(inventory);
            gameScreen->getLocalPlayer()->getInventory().printInventory();
        } else {
            pendingInventory = inventory;
        }
    };
    networkClient.onUpdateMapReceived = [&](const std::tuple<uint8_t, uint8_t, Cell>& update) {
        if (gameScreen) {
            auto [x, y, updatedCell] = update;
            gameScreen->getClientMap().getMap()[y][x] = updatedCell;
        }
    };
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (currentState == GameState::Connect) {
                connectScreen.handleEvent(event);
            } else if (currentState == GameState::Lobby && lobbyScreen) {
                lobbyScreen->handleEvent(event);
            }
            else if (currentState == GameState::InGame && gameScreen) {
                gameScreen->handleEvent(event);
            }
        }

        if (currentState == GameState::Connect && connectScreen.isConnectRequested()) {
            std::string ip = connectScreen.getIp();
            if (networkClient.start(ip)) {
                networkRunning = true;
                currentState = GameState::Lobby;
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

        if (currentState == GameState::Lobby && lobbyScreen == nullptr) {
            
            lobbyScreen = new LobbyScreen(window, networkRunning, currentState,&networkClient);
        }
        if (currentState == GameState::InGame && gameScreen == nullptr) {
            int id = lobbyScreen->getId();
            delete lobbyScreen;
            gameScreen = new GameScreen(window, networkRunning, currentState, &networkClient, id);

            if (networkClient.pendingMap) {
                gameScreen->loadMap(networkClient.pendingMap.value());
                networkClient.pendingMap.reset();
            }

            if (pendingInventory) {
                gameScreen->getLocalPlayer()->setInventory(pendingInventory.value());
                pendingInventory.reset();
            }
            gameScreen->fillRemotedPlayer(nbPlayer);
        }

        window.clear(sf::Color(128, 128, 128));

        if (currentState == GameState::Connect) {
            connectScreen.update();
            connectScreen.render();
        } else if (currentState == GameState::Lobby && lobbyScreen) {
            lobbyScreen->update();
            lobbyScreen->render();
        }
        else if (currentState == GameState::InGame && gameScreen) {
            gameScreen->update();
            gameScreen->render();
        }

        
        window.display();
    }

    networkClient.stop();
    delete lobbyScreen;

    return 0;
}
