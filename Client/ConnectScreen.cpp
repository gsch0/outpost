#include "ConnectScreen.hpp"
#include <iostream>

ConnectScreen::ConnectScreen(sf::RenderWindow& windowRef) : window(windowRef) {
    if (!font.loadFromFile("Assets/arial.ttf")) {
        std::cerr << "Erreur : police non chargée.\n";
        std::exit(1);
    }

    label.setFont(font);
    label.setString("Entrez l'adresse IP : ");
    label.setCharacterSize(24);
    label.setPosition(20, 40);

    inputBox.setSize(sf::Vector2f(250.f, 35.f));
    inputBox.setFillColor(sf::Color::White);
    inputBox.setPosition(295.f, 40.f);

    inputText.setFont(font);
    inputText.setString("localhost");
    inputText.setCharacterSize(24);
    inputText.setFillColor(sf::Color::Black);
    inputText.setPosition(300.f, 40.f);

    // connectButton.setSize(sf::Vector2f(200, 50));
    // connectButton.setPosition(295.f, 100.f);
    // connectButton.setFillColor(sf::Color::White);

    // // Texte du bouton
    // connectButtonText.setFont(font);
    // connectButtonText.setString("Start");
    // connectButtonText.setCharacterSize(20);
    // connectButtonText.setFillColor(sf::Color::Black);
    // connectButtonText.setPosition(310.f, 110.f);

}

void ConnectScreen::handleEvent(sf::Event& event) {
    if (event.type == sf::Event::TextEntered) {
        if (event.text.unicode == '\r' || event.text.unicode == '\n') {
            // Demande de connexion
            connectRequested = true;
        } else if (event.text.unicode == '\b') {
            if (!ip.empty())
                ip.pop_back();
        } else if (event.text.unicode < 128) {
            ip += static_cast<char>(event.text.unicode);
        }
        inputText.setString(ip);
    }
   
}

void ConnectScreen::update() {
    // Rien à faire ici pour l'instant
}

void ConnectScreen::render() {
    window.draw(label);
    window.draw(inputBox);
    window.draw(inputText);
    
    // window.draw(connectButton);
    // window.draw(connectButtonText);
}
