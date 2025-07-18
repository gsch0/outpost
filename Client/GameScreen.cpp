#include "GameScreen.hpp"
#include <iostream>

GameScreen::GameScreen(sf::RenderWindow& windowRef, std::atomic<bool>& running, GameState& stateRef,NetworkClient* clientPtr,int playerId)
    : window(windowRef), networkRunning(running), gameState(stateRef),client(clientPtr),id(playerId),localPlayer(playerId, sf::Vector2f(300.f, 300.f))
{
    if (!font.loadFromFile("Assets/arial.ttf")) {
        std::cerr << "Erreur : police non chargée.\n";
        std::exit(1);
    }

    window.setTitle("Game "+std::to_string(id));
    
    std::cout << "Game initialized.\n";
    cameraView.setSize(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    cameraView.setCenter(localPlayer.getPosition());
    // idLabel.setFont(font);
    // idLabel.setString("ID");
    // idLabel.setCharacterSize(20);
    // idLabel.setPosition(5, 5);

    // connectButton.setSize(sf::Vector2f(200, 40));
    // connectButton.setPosition(300.f, 550.f);
    // connectButton.setFillColor(sf::Color::White);

    // // Texte du bouton
    // connectButtonText.setFont(font);
    // connectButtonText.setString("Start");
    // connectButtonText.setCharacterSize(20);
    // connectButtonText.setFillColor(sf::Color::Black);
    // connectButtonText.setPosition(375.f, 555.f);
}

GameScreen::~GameScreen() {
    std::cout << "Lobby shutting down.\n";
}


void GameScreen::handleEvent(sf::Event& event) {
    // Tu peux gérer les événements clavier, souris ici
   
    if (event.type == sf::Event::GainedFocus) {
        windowHasFocus = true;
        // std::cout << "Window gained focus\n";
    } else if (event.type == sf::Event::LostFocus) {
        windowHasFocus = false;
        // std::cout << "Window lost focus\n";
    }
}


void GameScreen::update() {
    // Mets à jour le jeu ici
    
    if (windowHasFocus) {
        localPlayer.handleInput();
        cameraView.setCenter(localPlayer.getPosition());
    }

    localPlayer.update();
    for (auto& player : remotePlayers) {
        player.update();
    }
    
    auto now = std::chrono::steady_clock::now();
    if (now - lastSendTime >= std::chrono::milliseconds(20)) {
        auto moves = localPlayer.getMoves();
        if (!moves.empty()) {
            auto packet = createMovesPacket(static_cast<uint8_t>(id),moves);
            client->sendReliable(packet);

            localPlayer.clearMoves(); // vider les moves après envoi
        }
        lastSendTime = now;
    }
}

void GameScreen::render() {
    window.setView(cameraView);
    
    clientMap.render(window,cameraView);
    for(auto &player: remotePlayers){
        player.render(window);
    }
    localPlayer.render(window);
    
}

void GameScreen::updatePlayerPosition(int id, const sf::Vector2f& position) {
    // Met à jour la position du joueur distant
    if (id == this->id) {
        localPlayer.setPosition(position,0);
        return; // On met à jour la position du joueur local
    }else{
        for (auto& player : remotePlayers) {
            if (player.getId() == id) {
                player.setPosition(position,1);
                return; // On a trouvé le joueur, on peut sortir de la boucle
            }
        }
    }
    
    // Si le joueur n'est pas trouvé, on peut choisir de l'ajouter ou de gérer l'erreur
    // std::cout << "Player with ID " << id << " not found in remote players.\n";
}

void GameScreen::fillRemotedPlayer(int nbrePlayer) {
    // std::cout << "Nombre de joueurs : " << nbrePlayer << " | Mon ID : " << id << std::endl;

    remotePlayers.clear();  // Au cas où la fonction serait appelée plusieurs fois

    for (int i = 1; i < nbrePlayer+1; ++i) {
        if (i != id) {
            Player player(i, sf::Vector2f(300.f, 300.f));
            remotePlayers.push_back(player);
        }
    }

   
    // std::cout << "Joueurs distants ajoutes : ";
    // for (const auto& p : remotePlayers) {
    //     std::cout << p.id << " ";
    // }
    // std::cout << std::endl;
}

void GameScreen::loadMap( std::vector<std::vector<Cell>>& mapData) {
    std::cout << "Setting map data in GameScreen.\n";
    clientMap.loadMap(mapData);
}