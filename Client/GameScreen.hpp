#pragma once

#include <SFML/Graphics.hpp>
#include <thread>
#include <atomic>
#include "GameState.hpp"

class GameScreen {
public:
    GameScreen(sf::RenderWindow& window, std::atomic<bool>& networkRunning, GameState& state);
    ~GameScreen();

    void handleEvent(sf::Event& event);
    void update();
    void render();
    void setPlayerId(int id);

private:
    sf::RenderWindow& window;
    std::atomic<bool>& networkRunning;
    GameState& gameState;
    int playerId;
    sf::Text idLabel;
    sf::Font font;

    // À compléter plus tard avec : joueur, carte, entités, HUD...
};
