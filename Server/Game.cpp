#include "Game.hpp"
#include <iostream>

Game::Game(NetworkServer* server)
    : currentPhase(GamePhase::Day), phaseTimer(60.0f),serverMap(), server(server){

    
    
    server->sendMap(serverMap.serialize());

}



void Game::update(float deltaTime) {
    phaseTimer -= deltaTime;
    if (phaseTimer <= 0.0f) {
        switchPhase();
    }
}

void Game::addPlayer(uint32_t id, const std::string& name) {
    players[id] = Player{ id, name, 0.f, 100.f }; // Position initiale (0, 0)
    std::cout << "Player " << name << " joined.\n";
}

void Game::removePlayer(uint32_t id) {
    players.erase(id);
    std::cout << "Player " << id << " left.\n";
}

GamePhase Game::getPhase() const {
    return currentPhase;
}

void Game::switchPhase() {
    if (currentPhase == GamePhase::Day) {
        currentPhase = GamePhase::Night;
    } else {
        currentPhase = GamePhase::Day;
    }
    phaseTimer = 60.0f;
    std::cout << "Phase switched to " << (currentPhase == GamePhase::Day ? "Day" : "Night") << ".\n";
}
