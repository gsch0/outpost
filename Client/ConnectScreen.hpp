#pragma once
#include "NetworkClient.hpp"

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>

class ConnectScreen {
public:
    ConnectScreen(sf::RenderWindow& windowRef);

    void handleEvent(sf::Event& event);
    void update();
    void render();

    std::string getIp() const { return ip; }
    bool isConnectRequested() const { return connectRequested; }
    void resetConnectRequest() { connectRequested = false; }

private:
    sf::RenderWindow& window;

    sf::Font font;
    sf::Text label;
    sf::RectangleShape inputBox;
    sf::Text inputText;
    

    std::string ip;
    bool connectRequested = false;
};
