#include "GameScreen.hpp"
#include <iostream>

GameScreen::GameScreen(sf::RenderWindow& windowRef, std::atomic<bool>& running, GameState& stateRef, NetworkClient* clientPtr, int playerId)
    : window(windowRef), networkRunning(running), gameState(stateRef), client(clientPtr), id(playerId)
{
    if (!font.loadFromFile("Assets/arial.ttf")) {
        std::cerr << "Erreur : police non chargée.\n";
        std::exit(1);
    }
    
    if (!itemTexture.loadFromFile("Assets/items.png")) {
        std::cerr << "Erreur de chargement de items.png\n";
    }else {
        std::cout << "items.png chargé avec succès\n";
    }
    window.setTitle("Game " + std::to_string(id));
    std::cout << "Game initialized.\n";

    cameraView.setSize(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
}

GameScreen::~GameScreen() {
    std::cout << "Lobby shutting down.\n";
}

void GameScreen::handleEvent(sf::Event& event) {
    if (event.type == sf::Event::GainedFocus) {
        windowHasFocus = true;
    } else if (event.type == sf::Event::LostFocus) {
        windowHasFocus = false;
    }else if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Tab) {
            inventoryOpen = !inventoryOpen; // Toggle l'état de l'inventaire
            std::cout << (inventoryOpen ? "Inventory opened" : "Inventory closed") << std::endl;
        }
    }else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f clickPos = window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
        handleClick(clickPos);
    }
}

void GameScreen::handleClick(const sf::Vector2f& clickPos) {
    // Convertit la position du clic en coordonnées de tuile
    auto tile = IsoUtils::getTilePosition(clickPos);
    auto& map = clientMap.getMap();  // Récupère la référence à la carte actuelle

    // Vérifie si la tuile est hors des limites de la carte
    if (tile.x < 0 || tile.x >= map[0].size() || tile.y < 0 || tile.y >= map.size()) {
        std::cout << "Clique hors map\n";
        return;
    }

    // Récupère le type de la tuile
    auto tileType = map[tile.y][tile.x].getTopTile()->type;

    // Affiche le type de la tuile
    
    if (static_cast<int>(tileType) != 0){
        std::cout << "Tuile cliquée: (" << tile.x << ", " << tile.y << "), type: " << static_cast<int>(tileType) << "\n";
        auto collectpacket = createCollectPacket(id,static_cast<TileType>(tileType),tile);
        client->sendReliable(collectpacket);
    }
}

void GameScreen::update() {
    if (localPlayer && windowHasFocus) {
        localPlayer->handleInput(clientMap,window);
        cameraView.setCenter(localPlayer->getPosition());
    }

    if (localPlayer)
        localPlayer->update();

    for (auto& player : remotePlayers) {
        player.update();
    }

    auto now = std::chrono::steady_clock::now();
    if (now - lastSendTime >= std::chrono::milliseconds(20)) {
        if (localPlayer) {
            auto moves = localPlayer->getMoves();
            if (!moves.empty()) {
                auto packet = createMovesPacket(static_cast<uint8_t>(id), moves);
                client->sendReliable(packet);
                localPlayer->clearMoves();
            }
        }
        lastSendTime = now;
    }
}
inline sf::IntRect getItemTextureRect(uint8_t id) {
    int iconSize = 48;
    int columns = 2;
    int x = id* iconSize;
    int y = iconSize *id;
    return sf::IntRect(x, y, iconSize, iconSize);
}

void GameScreen::ShowInventory() {
    if (clickCooldownClock.getElapsedTime().asSeconds() >= clickCooldown) {
        canClick = true;
    }

    const Inventory& inventory = localPlayer->getInventory();
    
    sf::RectangleShape inventoryBox(sf::Vector2f(window.getSize().x, window.getSize().y));
    inventoryBox.setFillColor(sf::Color(50, 50, 50, 200)); // Couleur semi-transparente
    inventoryBox.setPosition(0.f, 0.f);
    window.draw(inventoryBox);

    float recipeStartY = 0.f; // Position verticale sous l'inventaire
    float recipeX = 0.f;

    float iconSize = 48.f;
    float spacing = 8.f;

    for (const auto& recipe : allRecipes) {
        float x = recipeX;

        

        // Résultat
        sf::Sprite resultSprite;
        resultSprite.setTexture(itemTexture);
        
        switch (static_cast<int>(recipe.result)) {
            case 2:
                resultSprite.setTextureRect({0 * 48, 0 * 48, 48, 48});
                break;
            case 3:
                resultSprite.setTextureRect({1 * 48, 0 * 48, 48, 48});
                break;
            case 4:
                resultSprite.setTextureRect({0 * 48, 1 * 48, 48, 48});
                break;
            // Ajoute d'autres cases si nécessaire
        }

        resultSprite.setPosition(x, recipeStartY);
        resultSprite.setScale(1.5f, 1.5f); // Ajuste la taille de l'icône
        window.draw(resultSprite);

        // Quantité résultat
        sf::Text resQtyText;
        resQtyText.setFont(font);
        resQtyText.setCharacterSize(12);
        resQtyText.setFillColor(sf::Color::White);
        resQtyText.setString("x" + std::to_string(recipe.resultQuantity));
        resQtyText.setPosition(x+35.f*1.5, recipeStartY + iconSize);
        window.draw(resQtyText);

        sf::FloatRect resultBounds = resultSprite.getGlobalBounds();
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);

        if (resultBounds.contains(static_cast<sf::Vector2f>(mousePos))) {
            // Afficher l'infobulle avec les ingrédients
            std::string tooltipText = "Craft:\n";
            for (const auto& ingredient : recipe.ingredients) {
                tooltipText += "- " + getItemNameFromId(static_cast<uint8_t>(ingredient.first)) + " x" + std::to_string(ingredient.second) + "\n";
            }

            sf::Text tooltip;
            tooltip.setFont(font);
            tooltip.setString(tooltipText);
            tooltip.setCharacterSize(14);
            tooltip.setFillColor(sf::Color::White);

            sf::FloatRect textBounds = tooltip.getLocalBounds();
            sf::RectangleShape tooltipBox;
            tooltipBox.setSize({textBounds.width + 10.f, textBounds.height + 10.f});
            tooltipBox.setFillColor(sf::Color(30, 30, 30, 220));
            tooltipBox.setOutlineColor(sf::Color::White);
            tooltipBox.setOutlineThickness(1.f);
            tooltipBox.setPosition(mousePos.x + 10.f, mousePos.y + 10.f);
            tooltip.setPosition(mousePos.x + 15.f, mousePos.y + 15.f);

            window.draw(tooltipBox);
            window.draw(tooltip);

            if (sf::Mouse::isButtonPressed(sf::Mouse::Left)&&canClick) {
                // Ici, on détecte un clic gauche : lancer le craft
                std::cout << "Clique détecté sur l'item crafté : "
                        << static_cast<int>(recipe.result) << std::endl;
                
                auto craftPacket = createCraftPacket(static_cast<uint8_t>(id),recipe.result);
                client->sendReliable(craftPacket);
                canClick = false;

                clickCooldownClock.restart();


                //static_cast<int>(recipe.result)
            }
        }

        // Décaler vers le bas pour la prochaine recette
        recipeStartY += iconSize + 25.f;
        x += 20.f;

    }

    



    const int columns = 8;
    const int rows = 3;
    const float slotSize = 48.f;
    const float padding = 10.f;
    const float slotSpacing = slotSize + padding;

    float totalWidth = columns * slotSpacing - padding;
    float totalHeight = rows * slotSpacing - padding;

    float startX = (window.getSize().x - totalWidth) / 2.f;
    float startY = (window.getSize().y - totalHeight) / 2.f;

    const std::vector<Item>& items = inventory.getItems();

    

    size_t itemIndex = 0;
    for (int j = 0; j < rows; ++j) {
        for (int i = 0; i < columns; ++i) {
            sf::Vector2f pos(startX + i * slotSpacing, startY + j * slotSpacing);

            // Dessiner la case
            sf::RectangleShape itemBox(sf::Vector2f(slotSize, slotSize));
            itemBox.setPosition(pos);
            itemBox.setFillColor(sf::Color::White);
            itemBox.setOutlineColor(sf::Color(150, 150, 150));
            itemBox.setOutlineThickness(2.f);
            window.draw(itemBox);

            // Si un item est présent, l'afficher
            if (itemIndex < items.size() && items[itemIndex].quantity > 0) {
                const Item& item = items[itemIndex];
               
                

                // Sprite d'icône
                sf::Sprite itemSprite;
                itemSprite.setTexture(itemTexture);
                itemSprite.setColor(sf::Color(255, 255, 255, 255));
                switch(static_cast<int>(item.id)){
                    case 2:
                        itemSprite.setTextureRect({ 0*48, 0 * 48, 48, 48 });
                        break;
                    case 3:
                        itemSprite.setTextureRect({1* 48, 0 * 48, 48, 48 });
                        break;
                    case 4:
                        itemSprite.setTextureRect({0 * 48, 1 * 48, 48, 48});
                        break;
                
                }
                itemSprite.setPosition(pos);
                window.draw(itemSprite);
                

                    // Texte (quantité)
                sf::Text itemText;
                itemText.setFont(font);
                itemText.setCharacterSize(12);
                itemText.setFillColor(sf::Color::Black);
                itemText.setString("x" + std::to_string(item.quantity));
                itemText.setPosition(pos.x + 2, pos.y + slotSize - 14);
                window.draw(itemText);

                // TODO: Si tu as une icône, tu peux dessiner un sprite ici
            }

            ++itemIndex;
        }
    }
}


void GameScreen::render() {
    
    window.setView(cameraView);
    clientMap.render(window, cameraView);

    for (auto& player : remotePlayers) {
        player.render(window);
    }

    if (localPlayer)
        localPlayer->render(window);

    if (inventoryOpen) {
        // Sauvegarde la vue courante (camera)
        sf::View oldView = window.getView();

        // Utilise la vue par défaut (plein écran)
        window.setView(window.getDefaultView());

        ShowInventory(); // Dessine l'inventaire en "vue écran"

        // Restaure la caméra du jeu
        window.setView(oldView);
    }
    
}

void GameScreen::updatePlayerPosition(int playerId, const sf::Vector2f& position) {
    
    if (playerId == this->id) {
        if (localPlayer)
            localPlayer->setPositionLerp(position);
        return;
    }

    for (auto& player : remotePlayers) {
        
        if (player.getId() == playerId) {
            // std::cout << "Updating position for player ID: " << playerId << "\n";
            sf::Vector2f oldPos = player.getPosition();
            player.setPositionLerp(position);

            sf::Vector2f delta = position - oldPos;
            std::vector<MoveType> movesRecus;
            const float threshold = 0.1f;

            if (std::abs(delta.x) < threshold && std::abs(delta.y) < threshold) {
                movesRecus.clear();
            } else if (delta.x > threshold && delta.y > threshold) {
                movesRecus.push_back(MoveType::DownRight);
            } else if (delta.x < -threshold && delta.y > threshold) {
                movesRecus.push_back(MoveType::DownLeft);
            } else if (delta.x > threshold && delta.y < -threshold) {
                movesRecus.push_back(MoveType::UpRight);
            } else if (delta.x < -threshold && delta.y < -threshold) {
                movesRecus.push_back(MoveType::UpLeft);
            } else if (delta.x > threshold) {
                movesRecus.push_back(MoveType::Right);
            } else if (delta.x < -threshold) {
                movesRecus.push_back(MoveType::Left);
            } else if (delta.y > threshold) {
                movesRecus.push_back(MoveType::Down);
            } else if (delta.y < -threshold) {
                movesRecus.push_back(MoveType::Up);
            }

            player.setMoves(movesRecus);
            return;
        }
    }
}

void GameScreen::fillRemotedPlayer(int nbrePlayer) {
    remotePlayers.clear();

    for (int i = 1; i <= nbrePlayer; ++i) {
        if (i != id) {
            Player player(i, sf::Vector2f(0.f, 100.f));
            remotePlayers.push_back(player);
        }
    }
}

void GameScreen::loadMap(std::vector<std::vector<Cell>>& mapData) {
    std::cout << "Setting map data in GameScreen.\n";
    clientMap.loadMap(mapData);

    // Initialisation du joueur après chargement de la map
    initPlayer(sf::Vector2f( 0.f,100.f)); // Ou une vraie position spawn
}

void GameScreen::initPlayer(const sf::Vector2f& spawnPosition) {
    localPlayer.emplace(id, spawnPosition);
    cameraView.setCenter(spawnPosition);
}
