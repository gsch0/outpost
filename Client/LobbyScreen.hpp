#pragma once

#include <SFML/Graphics.hpp>
#include <thread>
#include <atomic>
#include "GameState.hpp"
#include "NetworkClient.hpp"
#include "../Network/PacketUtils.hpp"
class LobbyScreen {
public:
    LobbyScreen(sf::RenderWindow& window, std::atomic<bool>& networkRunning, GameState& state, NetworkClient* clientPtr);
    ~LobbyScreen();

    void handleEvent(sf::Event& event);
    void update();
    void render();
    void setPlayerId(int id);
    int getId();

private:
    sf::RenderWindow& window;
    std::atomic<bool>& networkRunning;
    GameState& gameState;
    NetworkClient* client = nullptr;

    int playerId;
    sf::Text idLabel;
    sf::Font font;
    sf::RectangleShape connectButton;     // ← Le bouton
    sf::Text connectButtonText;
    
    // À compléter plus tard avec : joueur, carte, entités, HUD...
};
