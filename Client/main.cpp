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
        std::cout << "OnMAPRECEIVED\n";
        if (gameScreen) {
            std::cout << "Load map...\n";
            gameScreen->loadMap(map);
            gameScreen->mapReady = true;
            currentState = GameState::InGame;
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

            if (y < map.size() && x < map[y].size()) {
                map[y][x] = updatedCell;
            } else {
                std::cerr << "Mise à jour de la map ignorée : indices hors limites x=" << (int)x << ", y=" << (int)y << "\n";
            }
        } else {
            std::cerr << "Mise à jour reçue avant chargement de la map\n";
        }
    };
    networkClient.onGamePhaseReceived = [&](GamePhase phase) {
        if (gameScreen) {
            gameScreen->setGamePhase(phase);
           
        }
    };
    networkClient.onMonstersReceived = [&](std::vector<std::unique_ptr<Monster>>&& receivedMonsters) {
        if (!gameScreen || !gameScreen->mapReady) {
            std::cerr << "⚠️ Reçu monstres alors que la map n’est PAS prête. On ignore.\n";
            return;
        }

        gameScreen->setMonsters(std::move(receivedMonsters));
        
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
            std::cout << "Initialisation du GameScreen...\n";
            int id = lobbyScreen->getId();
            delete lobbyScreen;
            gameScreen = new GameScreen(window, networkRunning, currentState, &networkClient, id);

            if (networkClient.pendingMap) {
                std::cout << "Chargement de la map en attente...\n";
                gameScreen->loadMap(networkClient.pendingMap.value());
                networkClient.pendingMap.reset();
                gameScreen->mapReady = true;
                currentState = GameState::InGame;
            }

            // 1. Initialise d'abord le joueur local (sans charger la map)
            gameScreen->initPlayer(sf::Vector2f(0.f, 6000.f));
            
            // 2. Vérifie que le joueur est bien initialisé
            if (!gameScreen->getLocalPlayer().has_value()) {
                std::cerr << "Erreur critique : Échec de l'initialisation du joueur local\n";
                return -1;
            }

            // 3. Charge la map si disponible
            

            // 4. Initialise les autres joueurs
            gameScreen->fillRemotedPlayer(nbPlayer);

            // 5. Charge l'inventaire en attente si disponible
            if (pendingInventory) {
                try {
                    std::cout << "Chargement de l'inventaire en attente...\n";
                    gameScreen->getLocalPlayer()->setInventory(pendingInventory.value());
                    std::cout << "Inventaire chargé avec succès.\n";
                } catch (const std::exception& e) {
                    std::cerr << "Erreur lors du chargement de l'inventaire : " << e.what() << std::endl;
                }
                pendingInventory.reset();
            }

            std::cout << "Initialisation du GameScreen terminée.\n";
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
