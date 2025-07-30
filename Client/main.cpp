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
    int nbPlayer = 0;

    // Callbacks réseau
    networkClient.onIdReceived = [&](int id) {
        if (lobbyScreen) lobbyScreen->setPlayerId(id);
    };
    networkClient.onStartGameReceived = [&](int nbrePlayer) {
        currentState = GameState::InGame;
        nbPlayer = nbrePlayer;
    };
    networkClient.onMapReceived = [&](std::vector<std::vector<Cell>>& map) {
        if (gameScreen) {
            gameScreen->loadMap(map);
            gameScreen->mapReady = true;
        } else {
            networkClient.pendingMap = map;
        }
    };
    networkClient.onPositionReceived = [&](int id, const sf::Vector2f position) {
        if (gameScreen) gameScreen->updatePlayerPosition(id, position);
    };
    networkClient.onInventorySyncReceived = [&](const Inventory& inventory) {
        if (gameScreen && gameScreen->getLocalPlayer().has_value()) {
            gameScreen->getLocalPlayer()->setInventory(inventory);
        } else {
            pendingInventory = inventory;
        }
    };
    networkClient.onUpdateMapReceived = [&](const std::tuple<uint8_t, uint8_t, Cell>& update) {
        if (gameScreen && gameScreen->mapReady) {
            auto [x, y, updatedCell] = update;
            auto& map = gameScreen->getClientMap().getMap();
            
            // ✅ Ajoute cette vérification
            if (y < map.size() && x < map[y].size()) {
                map[y][x] = updatedCell;
            } else {
                std::cerr << "Erreur: coordonnées map invalides: x=" << (int)x 
                        << ", y=" << (int)y << ", map size: " 
                        << map.size() << "x" << (map.empty() ? 0 : map[0].size()) << std::endl;
            }
        }
    };
    networkClient.onGamePhaseReceived = [&](GamePhase phase) {
        if (gameScreen) gameScreen->setGamePhase(phase);
    };
    networkClient.onMonstersReceived = [&](std::vector<std::unique_ptr<Monster>>&& receivedMonsters) {
        if (gameScreen && gameScreen->mapReady) {
            gameScreen->setMonsters(std::move(receivedMonsters));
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
            } else if (currentState == GameState::InGame && gameScreen) {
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
            }
            connectScreen.resetConnectRequest();
        }

        if (networkRunning && networkClient.isConnected()) {
            networkClient.processIncomingMessages([](const std::string& msg) {
                std::cout << "Message reçu: " << msg << "\n";
            });
        }

        if (currentState == GameState::Lobby && lobbyScreen == nullptr) {
            lobbyScreen = new LobbyScreen(window, networkRunning, currentState, &networkClient);
        }
        if (currentState == GameState::InGame && gameScreen == nullptr) {
            int id = lobbyScreen ? lobbyScreen->getId() : 0;
            delete lobbyScreen;
            lobbyScreen = nullptr;
            gameScreen = new GameScreen(window, networkRunning, currentState, &networkClient, id);

            // 1. Charge la map si disponible
            if (networkClient.pendingMap) {
                gameScreen->loadMap(networkClient.pendingMap.value());
                networkClient.pendingMap.reset();
                gameScreen->mapReady = true;
            }
            // 2. Initialise le joueur local (après la map)
            if (!gameScreen->getLocalPlayer().has_value()) {
                gameScreen->initPlayer(sf::Vector2f(0.f, 6000.f));
            }
            if (!gameScreen->getLocalPlayer().has_value()) {
                std::cerr << "Erreur critique : Échec de l'initialisation du joueur local\n";
                return -1;
            }
            // 3. Initialise les autres joueurs
            gameScreen->fillRemotedPlayer(nbPlayer);
            // 4. Charge l'inventaire en attente si disponible
            if (pendingInventory) {
                try {
                    gameScreen->getLocalPlayer()->setInventory(pendingInventory.value());
                } catch (const std::exception& e) {
                    std::cerr << "Erreur lors du chargement de l'inventaire : " << e.what() << std::endl;
                }
                pendingInventory.reset();
            }
        }

        window.clear(sf::Color(128, 128, 128));
        if (currentState == GameState::Connect) {
            connectScreen.update();
            connectScreen.render();
        } else if (currentState == GameState::Lobby && lobbyScreen) {
            lobbyScreen->update();
            lobbyScreen->render();
        } else if (currentState == GameState::InGame && gameScreen) {
            gameScreen->update();
            gameScreen->render();
        }
        window.display();
    }

    networkClient.stop();
    delete lobbyScreen;
    delete gameScreen;
    return 0;
}

