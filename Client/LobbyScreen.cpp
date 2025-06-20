#include "LobbyScreen.hpp"
#include <iostream>

LobbyScreen::LobbyScreen(sf::RenderWindow& windowRef, std::atomic<bool>& running, GameState& stateRef,NetworkClient* clientPtr)
    : window(windowRef), networkRunning(running), gameState(stateRef),client(clientPtr)
{
    if (!font.loadFromFile("Assets/arial.ttf")) {
        std::cerr << "Erreur : police non chargée.\n";
        std::exit(1);
    }

    window.setTitle("Lobby");
    
    std::cout << "Lobby initialized.\n";
    idLabel.setFont(font);
    idLabel.setString("ID");
    idLabel.setCharacterSize(20);
    idLabel.setPosition(5, 5);

    connectButton.setSize(sf::Vector2f(200, 40));
    connectButton.setPosition(300.f, 550.f);
    connectButton.setFillColor(sf::Color::White);

    // Texte du bouton
    connectButtonText.setFont(font);
    connectButtonText.setString("Start");
    connectButtonText.setCharacterSize(20);
    connectButtonText.setFillColor(sf::Color::Black);
    connectButtonText.setPosition(375.f, 555.f);
}

LobbyScreen::~LobbyScreen() {
    std::cout << "Lobby shutting down.\n";
}

void LobbyScreen::setPlayerId(int id) {
    playerId = id;
    idLabel.setString("ID: " + std::to_string(playerId));
}

void LobbyScreen::handleEvent(sf::Event& event) {
    // Tu peux gérer les événements clavier, souris ici
    
     if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            
            sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);
            // std::cout << connectButton.getGlobalBounds().left << " / " << connectButton.getGlobalBounds().top << std::endl;

            if (connectButton.getGlobalBounds().contains(mousePos)) {
                std::vector<uint8_t> packet = createStartGamePacket(static_cast<uint8_t>(1));
                if (client && client->isConnected()) {
                    client->sendReliable(packet);
                }
                
            }
        }
    }
}

void LobbyScreen::update() {
    // Mets à jour le jeu ici
}

void LobbyScreen::render() {
    // Dessine les éléments du jeu ici
    window.draw(idLabel);
    window.draw(connectButton);
    window.draw(connectButtonText);
}

int LobbyScreen::getId(){
    return playerId;
}