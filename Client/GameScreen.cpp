#include "GameScreen.hpp"
#include <iostream>

GameScreen::GameScreen(sf::RenderWindow& windowRef, std::atomic<bool>& running, GameState& stateRef)
    : window(windowRef), networkRunning(running), gameState(stateRef)
{
    if (!font.loadFromFile("Assets/arial.ttf")) {
        std::cerr << "Erreur : police non chargée.\n";
        std::exit(1);
    }

    window.setTitle("In Game");
    std::cout << "GameScreen initialized.\n";
    idLabel.setFont(font);
    idLabel.setString("ID");
    idLabel.setCharacterSize(10);
    idLabel.setPosition(5, 5);
}

GameScreen::~GameScreen() {
    std::cout << "GameScreen shutting down.\n";
}

void GameScreen::setPlayerId(int id) {
    playerId = id;
    idLabel.setString("ID: " + std::to_string(playerId));
}

void GameScreen::handleEvent(sf::Event& event) {
    // Tu peux gérer les événements clavier, souris ici
}

void GameScreen::update() {
    // Mets à jour le jeu ici
}

void GameScreen::render() {
    // Dessine les éléments du jeu ici
    window.draw(idLabel);
}
