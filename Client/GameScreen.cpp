#include "GameScreen.hpp"
#include <iostream>
#include "PerformanceProfiler.hpp"

GameScreen::GameScreen(sf::RenderWindow& windowRef, std::atomic<bool>& running, GameState& stateRef, NetworkClient* clientPtr, int playerId)
    : window(windowRef), networkRunning(running), gameState(stateRef), client(clientPtr), id(playerId)
{
    if (!font.loadFromFile("Assets/arial.ttf")) {
        std::cerr << "Erreur : police non chargée.\n";
        std::exit(1);
    }
    lastUpdateTime = std::chrono::steady_clock::now();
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

std::optional<Item> GameScreen::getClickedItem(
    const Inventory& inventory,
    sf::Vector2f clickPos,
    std::function<sf::Vector2f(size_t)> getSlotPosition,
    float slotSize
) {
    for (size_t i = 0; i < inventory.getSize(); ++i) {
        sf::Vector2f slotPos = getSlotPosition(i);
        sf::FloatRect bounds(slotPos.x, slotPos.y, slotSize, slotSize);

        const auto& optItem = inventory.getSlot(i);
        if (bounds.contains(clickPos) && optItem.has_value()) {
            return optItem;
        }
    }
    return std::nullopt;
}



size_t GameScreen::getInventorySlotIndexAtPosition(const sf::Vector2f& pos) const {
    const int columns = 8;
    const int rows = 3;
    const float slotSize = 48.f;
    const float padding = 10.f;
    const float slotSpacing = slotSize + padding;

    float totalWidth = columns * slotSpacing - padding;
    float totalHeight = rows * slotSpacing - padding;

    float startX = (window.getSize().x - totalWidth) / 2.f;
    float startY = (window.getSize().y - totalHeight) / 2.f;

    for (int j = 0; j < rows; ++j) {
        for (int i = 0; i < columns; ++i) {
            sf::Vector2f slotPos(startX + i * slotSpacing, startY + j * slotSpacing);
            sf::FloatRect slotRect(slotPos, sf::Vector2f(slotSize, slotSize));
            if (slotRect.contains(pos)) {
                return j * columns + i;
            }
        }
    }
    return SIZE_MAX; // Aucun slot trouvé
}


void GameScreen::handleEvent(sf::Event& event) {
    if (event.type == sf::Event::GainedFocus) {
        windowHasFocus = true;
    } else if (event.type == sf::Event::LostFocus) {
        windowHasFocus = false;
    }else if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Tab) {
            inventoryOpen = !inventoryOpen; // Toggle l'état de l'inventaire
            // std::cout << (inventoryOpen ? "Inventory opened" : "Inventory closed") << std::endl;
        }
        if (event.key.code == sf::Keyboard::Escape) {
            inventoryOpen = false; // Toggle l'état de l'inventaire
            craftingTableOpen = false; // Ferme la table de craft si elle est ouverte
            // std::cout << (inventoryOpen ? "Inventory opened" : "Inventory closed") << std::endl;
        }
        else if (event.key.code == sf::Keyboard::Num1) {
            useHotbarItem(0);
        } else if (event.key.code == sf::Keyboard::Num2) {
            useHotbarItem(1);
        } else if (event.key.code == sf::Keyboard::Num3) {
            useHotbarItem(2);
        } else if (event.key.code == sf::Keyboard::Num4) {
            useHotbarItem(3);
        } else if (event.key.code == sf::Keyboard::Num5) {
            useHotbarItem(4);
        }

        if (inventoryOpen){
            sf::View oldView = window.getView();
            window.setView(window.getDefaultView());
            sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
            sf::Vector2f mousePos = window.mapPixelToCoords(pixelPos);
            window.setView(oldView);

            int hoveredIndex = getInventorySlotIndexAtPosition(mousePos);
            if (hoveredIndex>=0){
                if (event.key.code == sf::Keyboard::Num1) {
                    assignItemToHotbar(0, hoveredIndex);
                } else if (event.key.code == sf::Keyboard::Num2) {
                    assignItemToHotbar(1, hoveredIndex);
                } else if (event.key.code == sf::Keyboard::Num3) {
                    assignItemToHotbar(2, hoveredIndex);
                } else if (event.key.code == sf::Keyboard::Num4) {
                    assignItemToHotbar(3, hoveredIndex);
                } else if (event.key.code == sf::Keyboard::Num5) {
                    assignItemToHotbar(4, hoveredIndex);
                }



            }
        }
        

    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Right ) {
        sf::Vector2f clickPos = window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
        handleClick(clickPos,true);
    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left ) {
        sf::Vector2f clickPos = window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
        handleClick(clickPos,false);
    }
    

    switch (event.type) {
        case sf::Event::MouseButtonPressed:
            if (event.mouseButton.button == sf::Mouse::Left && inventoryOpen) {
                sf::View oldView = window.getView();
                window.setView(window.getDefaultView());
                sf::Vector2f clickPos = window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
                window.setView(oldView);

                // Cherche l'item cliqué dans l'inventaire
                auto clickedItemOpt = getClickedItem(
                    localPlayer->getInventory(),
                    clickPos,
                    [this](size_t index) { return getSlotPosition(index); }, // lambda pour désambiguïser
                    slotSize
                );

                

                if (clickedItemOpt && clickedItemOpt->quantity > 0) {
                    draggedItem = *clickedItemOpt;
                    draggedFromIndex = getInventorySlotIndexAtPosition(clickPos);
                    dragOffset = clickPos - getSlotPosition(draggedFromIndex);
                    isDragging = true;

                    
                } else {
                    isDragging = false;
                }
            }
            break;

        case sf::Event::MouseMoved:
            // Rien à faire ici, le rendu dynamique du sprite suit la souris dans ShowInventory()
            break;

        case sf::Event::MouseButtonReleased:
            if (event.mouseButton.button == sf::Mouse::Left && isDragging) {
                if (dragDropCooldownClock.getElapsedTime().asSeconds() >= dragDropCooldown) {
                    sf::View oldView = window.getView();
                    window.setView(window.getDefaultView());
                    sf::Vector2f releasePos = window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
                    window.setView(oldView);

                    // Vérifie si le drop est dans la hotbar
                    int hotbarIndex = getHotbarSlotIndexAtPosition(releasePos);
                    if (hotbarIndex != -1) {
                        assignItemToHotbar(hotbarIndex, draggedFromIndex);
                        std::cout << "Item déplacé dans la hotbar au slot " << hotbarIndex << "\n";
                    } else {
                        // Sinon, déplace l'item dans l'inventaire
                        size_t targetIndex = getInventorySlotIndexAtPosition(releasePos);
                        localPlayer->getInventory().moveItem(draggedFromIndex, targetIndex);

                        if (static_cast<int>(targetIndex) != draggedFromIndex) {
                            auto movePacket = createInventoryMovePacket(id, draggedFromIndex, targetIndex);
                            client->sendReliable(movePacket);
                        }
                    }

                    dragDropCooldownClock.restart();
                }


                // Réinitialise toujours l'état de drag, même si on a cliqué sur le même slot
                isDragging = false;
                draggedItem = Item(); // vide
                draggedFromIndex = -1;
            }
            break;

        default:
            break;
}

   
}
int GameScreen::getHotbarSlotIndexAtPosition(const sf::Vector2f& pos) const {
    const float slotSize = 48.f;
    const float padding = 10.f;
    const float hotbarWidth = Hotbar::SLOT_COUNT * (slotSize + padding) - padding;
    const float startX = (window.getSize().x - hotbarWidth) / 2.f;
    const float startY = window.getSize().y - slotSize - 20.f; // Position en bas de l'écran

    for (int i = 0; i < Hotbar::SLOT_COUNT; ++i) {
        sf::Vector2f slotPos(startX + i * (slotSize + padding), startY);
        sf::FloatRect slotRect(slotPos, sf::Vector2f(slotSize, slotSize));
        if (slotRect.contains(pos)) {
            return i; // Retourne l'index du slot de la hotbar
        }
    }
    return -1; // Aucun slot trouvé
}
void GameScreen::handleClick(const sf::Vector2f& clickPos,bool isRightClick) {
    // Convertit la position du clic en coordonnées de tuile
    if (inventoryOpen) return;
    auto tile = IsoUtils::getTilePosition(clickPos);
    auto& map = clientMap.getMap();  // Récupère la référence à la carte actuelle

    // Vérifie si la tuile est hors des limites de la carte
    if (tile.x < 0 || tile.x >= map[0].size() || tile.y < 0 || tile.y >= map.size()) {
        std::cout << "Clique hors map\n";
        return;
    }

    // Récupère le type de la tuile
    auto tileType = map[tile.y][tile.x].getTopTile()->type;

    if (static_cast<TileType>(tileType)==TileType::Grass&& getItemCategoryFromId(itemSelectitem.id) == ItemCategory::Block) {
        auto packet = createPlaceTilePacket(id, tile, itemSelectitem.id);
        client->sendReliable(packet);
        return;
       
    }
    if (static_cast<TileType>(tileType)==TileType::CraftingTable && isRightClick) {
        std::cout << "Crafting table clicked\n";
        craftingTableOpen = true;
        
        return;
       
    }
    // Affiche le type de la tuile
    
    if (static_cast<int>(tileType) != 0){
        std::cout << "Tuile cliquée: (" << tile.x << ", " << tile.y << "), type: " << static_cast<int>(tileType) << "\n";
        std::cout << "Item cat: " << static_cast<int>(itemSelectitem.category) << "\n";
        auto collectpacket = createCollectPacket(id,static_cast<TileType>(tileType),tile,itemSelectitem);
        client->sendReliable(collectpacket);
    }
}


void GameScreen::setMonsters(const std::vector<std::unique_ptr<Monster>>& monstersServer) {
    std::lock_guard<std::mutex> lock(monstersMutex);
    
    // 🚀 OPTIMISATION : Utilise unordered_map pour O(1) lookups
    std::unordered_map<uint8_t, size_t> existingMonstersIndex;
    for (size_t i = 0; i < monsters.size(); ++i) {
        if (monsters[i]) {
            existingMonstersIndex[monsters[i]->getId()] = i;
        }
    }
    
    std::vector<std::unique_ptr<Monster>> newMonsters;
    std::unordered_set<uint8_t> processedIds;
    
    // Met à jour ou réutilise les monstres existants
    for (const auto& serverMonster : monstersServer) {
        uint8_t id = serverMonster->getId();
        processedIds.insert(id);
        
        auto it = existingMonstersIndex.find(id);
        if (it != existingMonstersIndex.end()) {
            // 🚀 RÉUTILISE le monstre existant (pas de clonage!)
            auto& existingMonster = monsters[it->second];
            existingMonster->setTargetPosition(serverMonster->getPosition());
            existingMonster->setHealth(serverMonster->getHealth());
            newMonsters.push_back(std::move(existingMonster));
        } else {
            // Nouveau monstre : clone seulement si nécessaire
            auto cloned = serverMonster->clone();
            cloned->setTargetPosition(serverMonster->getPosition());
            newMonsters.push_back(std::move(cloned));
        }
    }
    
    // Remplace l'ancienne liste
    monsters = std::move(newMonsters);
}

sf::IntRect getTextureRectForItemId(uint8_t itemId) {
    switch (itemId) {
        case 2: return {0 * 48, 0 * 48, 48, 48}; // Exemple : bois
        case 3: return {1 * 48, 0 * 48, 48, 48}; // Exemple : pierre
        case 4: return {0 * 48, 1 * 48, 48, 48}; // Exemple : bâton
        case 5: return {1 * 48, 1 * 48, 48, 48}; // Exemple : pioche en bois
        case 6: return {2 * 48, 0 * 48, 48, 48}; // Exemple : bois
        case 7: return {2 * 48, 1 * 48, 48, 48}; // Exemple : bois
        case 8: return {3 * 48, 0 * 48, 48, 48}; // Exemple : bois
        case 9: return {3 * 48, 1 * 48, 48, 48}; // Exemple : bois
        default: return {0, 0, 48, 48}; // Valeur par défaut (icône vide)
    }
}

void GameScreen::showCraftingTable() {
    if (clickCooldownClock.getElapsedTime().asSeconds() >= clickCooldown) {
        canClick = true;
    }

    // Arrière-plan de la table de craft
    sf::RectangleShape craftingBox(sf::Vector2f(window.getSize().x / 3.f, window.getSize().y - 30.f));
    craftingBox.setFillColor(sf::Color(50, 50, 50, 200));
    craftingBox.setPosition(10.f, 10.f);
    window.draw(craftingBox);

    // Affichage des recettes
    float recipeStartY = 20.f;
    float recipeX = 20.f;
    float iconSize = 48.f;
    float spacing = 10.f;
    uint8_t recipeIndex = 0;

    for (const auto& recipe : allRecipes) {
        float x = recipeX + recipeIndex * (iconSize + spacing);

        // Affichage du sprite de l'item résultant
        sf::Sprite resultSprite;
        resultSprite.setTexture(itemTexture);
        resultSprite.setTextureRect(getTextureRectForItemId(static_cast<uint8_t>(recipe.result)));
        resultSprite.setPosition(x, recipeStartY);
        resultSprite.setScale(1.5f, 1.5f);
        window.draw(resultSprite);

        // Détection du survol souris
        sf::FloatRect resultBounds = resultSprite.getGlobalBounds();
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);

        if (resultBounds.contains(static_cast<sf::Vector2f>(mousePos))) {
            // Affichage du tooltip des ingrédients
            std::string tooltipText = "Craft:\n";
            for (const auto& ingredient : recipe.ingredients) {
                tooltipText += "- " + getItemNameFromId(static_cast<uint8_t>(ingredient.first)) +
               " x" + std::to_string(ingredient.second) + "\n";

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

            // Clic gauche pour crafter
            if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && canClick) {
                std::cout << "Clique détecté sur l'item crafté : " << static_cast<int>(recipe.result) << std::endl;
                auto craftPacket = createCraftPacket(static_cast<uint8_t>(id), recipe.result);
                client->sendReliable(craftPacket);
                canClick = false;
                clickCooldownClock.restart();
            }
        }

        recipeIndex++;
    }
}


    

void GameScreen::update() {
    auto now = std::chrono::steady_clock::now();
    std::chrono::duration<float> delta = now - lastUpdateTime;
    float deltaTime = delta.count(); // en secondes
    lastUpdateTime = now;

    if (localPlayer && windowHasFocus) {
        localPlayer->handleInput(clientMap,window);
        cameraView.setCenter(localPlayer->getPosition());
    }

    if (localPlayer)
        localPlayer->update();

    for (auto& player : remotePlayers) {
        player.update();
    }

    {
        std::lock_guard<std::mutex> lock(monstersMutex);
        for (auto& monster : monsters) {
            monster->update(deltaTime);
        }
    }
    
    // 🚀 OPTIMISATION : Réduction fréquence d'envoi des mouvements
    if (now - lastSendTime >= std::chrono::milliseconds(33)) { // 30 FPS au lieu de 50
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
    if (currentPhase == GamePhase::Night) {
    // Assombrissement progressif
    if (nightAlpha < maxNightAlpha) {
        nightAlpha += fadeSpeed * deltaTime;
        if (nightAlpha > maxNightAlpha)
            nightAlpha = maxNightAlpha;
    }
    // Lever du soleil éteint la nuit
    if (sunriseAlpha > 0.0f) {
        sunriseAlpha -= fadeSpeed * deltaTime;
        if (sunriseAlpha < 0.0f)
            sunriseAlpha = 0.0f;
        }
    }
    else if (currentPhase == GamePhase::Day) {
        // Nuit diminue
        if (nightAlpha > 0.0f) {
            nightAlpha -= fadeSpeed * deltaTime;
            if (nightAlpha < 0.0f)
                nightAlpha = 0.0f;
        }
        // Lever du soleil augmente progressivement
        if (sunriseAlpha < maxSunriseAlpha) {
            sunriseAlpha += fadeSpeed * deltaTime;
            if (sunriseAlpha > maxSunriseAlpha)
                sunriseAlpha = maxSunriseAlpha;
            
        }
    }
    else { // Day
        // Nuit disparue
        if (nightAlpha > 0.0f) {
            nightAlpha -= fadeSpeed * deltaTime;
            if (nightAlpha < 0.0f)
                nightAlpha = 0.0f;
        }
        // Lever du soleil disparait aussi (ou pas, selon l’effet voulu)
        if (sunriseAlpha > 0.0f) {
            sunriseAlpha -= fadeSpeed * deltaTime;
            if (sunriseAlpha < 0.0f)
                sunriseAlpha = 0.0f;
        }
    }

}
inline sf::IntRect getItemTextureRect(uint8_t id) {
    int iconSize = 48;
    int columns = 2;
    int x = id* iconSize;
    int y = iconSize *id;
    return sf::IntRect(x, y, iconSize, iconSize);
}

sf::Vector2f GameScreen::getSlotPosition(size_t index) const {
    const int columns = 8;
    const int rows = 3;
    const float slotSize = 48.f;
    const float padding = 10.f;
    const float slotSpacing = slotSize + padding;

    float totalWidth = columns * slotSpacing - padding;
    float totalHeight = rows * slotSpacing - padding;

    float startX = (window.getSize().x - totalWidth) / 2.f;
    float startY = (window.getSize().y - totalHeight) / 2.f;

    int col = index % columns;
    int row = index / columns;

    return sf::Vector2f(startX + col * slotSpacing, startY + row * slotSpacing);
}


void GameScreen::ShowInventory() {
    if (clickCooldownClock.getElapsedTime().asSeconds() >= clickCooldown) {
        canClick = true;
    }

    const Inventory& inventory = localPlayer->getInventory();

    // Arrière-plan de l'inventaire
    sf::RectangleShape inventoryBox(sf::Vector2f(window.getSize().x, window.getSize().y));
    inventoryBox.setFillColor(sf::Color(50, 50, 50, 200));
    inventoryBox.setPosition(0.f, 0.f);
    window.draw(inventoryBox);

    // ----------------------------
    // Affichage des recettes (inchangé)
    // ----------------------------
    float recipeStartY = 0.f;
    float recipeX = 0.f;
    float iconSize = 48.f;
    float spacing = 8.f;

    for (const auto& recipe : allRecipes) {
        if (static_cast<int>(recipe.result) ==4){
            float x = recipeX;

            sf::Sprite resultSprite;
            resultSprite.setTexture(itemTexture);
            resultSprite.setTextureRect(getTextureRectForItemId(static_cast<uint8_t>(recipe.result)));

            resultSprite.setPosition(x, recipeStartY);
            resultSprite.setScale(1.5f, 1.5f);
            window.draw(resultSprite);

            sf::Text resQtyText;
            resQtyText.setFont(font);
            resQtyText.setCharacterSize(12);
            resQtyText.setFillColor(sf::Color::White);
            resQtyText.setString("x" + std::to_string(recipe.resultQuantity));
            resQtyText.setPosition(x + 35.f * 1.5, recipeStartY + iconSize);
            window.draw(resQtyText);

            sf::FloatRect resultBounds = resultSprite.getGlobalBounds();
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);

            if (resultBounds.contains(static_cast<sf::Vector2f>(mousePos))) {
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

                if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && canClick) {
                    std::cout << "Clique détecté sur l'item crafté : " << static_cast<int>(recipe.result) << std::endl;
                    auto craftPacket = createCraftPacket(static_cast<uint8_t>(id), recipe.result);
                    client->sendReliable(craftPacket);
                    canClick = false;
                    clickCooldownClock.restart();
                }
            }

            recipeStartY += iconSize + 25.f;
            x += 20.f;
        }
    }

    // ----------------------------
    // Affichage de l'inventaire
    // ----------------------------
    const int columns = 8;
    const int rows = 3;
    const float slotSize = 48.f;
    const float padding = 10.f;
    const float slotSpacing = slotSize + padding;

    float totalWidth = columns * slotSpacing - padding;
    float totalHeight = rows * slotSpacing - padding;
    float startX = (window.getSize().x - totalWidth) / 2.f;
    float startY = (window.getSize().y - totalHeight) / 2.f;

    size_t slotIndex = 0;
    for (int j = 0; j < rows; ++j) {
        for (int i = 0; i < columns; ++i) {
            sf::Vector2f pos(startX + i * slotSpacing, startY + j * slotSpacing);

            // Dessine la case
            sf::RectangleShape itemBox(sf::Vector2f(slotSize, slotSize));
            itemBox.setPosition(pos);
            itemBox.setFillColor(sf::Color::White);
            itemBox.setOutlineColor(sf::Color(150, 150, 150));
            itemBox.setOutlineThickness(2.f);
            window.draw(itemBox);
            
           
        }
    }

    for (int j = 0; j < rows; ++j) {
        for (int i = 0; i < columns; ++i) {
            sf::Vector2f pos(startX + i * slotSpacing, startY + j * slotSpacing);

            // Récupère l’item à cet emplacement
            const std::optional<Item>& optItem = inventory.getSlot(slotIndex);
            if (optItem && optItem->quantity > 0) {
                const Item& item = *optItem;

                sf::Sprite itemSprite;
                itemSprite.setTexture(itemTexture);

                itemSprite.setTextureRect(getTextureRectForItemId(static_cast<uint8_t>(optItem->id)));


                if (isDragging && draggedFromIndex == slotIndex) {
                    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                    itemSprite.setPosition(mousePos - dragOffset);
                } else {
                    itemSprite.setPosition(pos);
                }

                window.draw(itemSprite);

                sf::Text itemText;
                itemText.setFont(font);
                itemText.setCharacterSize(12);
                itemText.setFillColor(sf::Color::Black);
                itemText.setString("x" + std::to_string(item.quantity));
                itemText.setPosition(pos.x + 2, pos.y + slotSize - 14);
                window.draw(itemText);
            }

            ++slotIndex;
        }
        
    }
}


void GameScreen::assignItemToHotbar(int hotbarIndex, size_t inventoryIndex) {
    if (localPlayer) {
        localPlayer->hotbar.assignSlotToHotbar(hotbarIndex, inventoryIndex);
        std::cout << "Slot " << inventoryIndex << " de l'inventaire assigné au slot " << hotbarIndex << " de la hotbar.\n";
    }
}

void GameScreen::renderHotbar() {
    const float slotSize = 48.f;
    const float padding = 10.f;
    const float hotbarWidth = Hotbar::SLOT_COUNT * (slotSize + padding) - padding;
    const float startX = (window.getSize().x - hotbarWidth) / 2.f;
    const float startY = window.getSize().y - slotSize - 20.f; // Position en bas de l'écran

    for (int i = 0; i < Hotbar::SLOT_COUNT; ++i) {
        sf::Vector2f pos(startX + i * (slotSize + padding), startY);

        // Dessiner la case
        sf::RectangleShape slotBox(sf::Vector2f(slotSize, slotSize));
        slotBox.setPosition(pos);
        slotBox.setFillColor(sf::Color::White);
        if (i == itemSelect) {
           slotBox.setOutlineColor(sf::Color(150, 0, 0));
            slotBox.setOutlineThickness(3.f);
        }else {
            slotBox.setOutlineColor(sf::Color(150, 150, 150));
            slotBox.setOutlineThickness(2.f);
        }
        
        window.draw(slotBox);

        // Si un slot est lié à un item de l'inventaire, dessiner son sprite
        const HotbarSlot& hotbarSlot = localPlayer->hotbar.getSlot(i);
        if (!hotbarSlot.isEmpty()) {
            const Inventory& inventory = localPlayer->getInventory();
            const std::optional<Item>& optItem = inventory.getSlot(hotbarSlot.inventoryIndex);

            if (optItem && optItem->quantity > 0) {
                const Item& item = *optItem;

                sf::Sprite itemSprite;
                itemSprite.setTexture(itemTexture);
                itemSprite.setTextureRect(getTextureRectForItemId(static_cast<uint8_t>(optItem->id)));

                itemSprite.setPosition(pos);
                window.draw(itemSprite);

                // Afficher la quantité
                sf::Text itemText;
                itemText.setFont(font);
                itemText.setCharacterSize(12);
                itemText.setFillColor(sf::Color::Black);
                itemText.setString("x" + std::to_string(item.quantity));
                itemText.setPosition(pos.x + 2, pos.y + slotSize - 14);
                window.draw(itemText);
            }
        }
    }
}


void GameScreen::useHotbarItem(int hotbarIndex) {
    if (localPlayer) {
        const HotbarSlot& hotbarSlot = localPlayer->hotbar.getSlot(hotbarIndex);
        if (!hotbarSlot.isEmpty()) {
            const Inventory& inventory = localPlayer->getInventory();
            const std::optional<Item>& optItem = inventory.getSlot(hotbarSlot.inventoryIndex);

            if (optItem && optItem->quantity > 0) {
                const Item& item = *optItem;
                // std::cout << "Utilisation de l'item " << item.id << " depuis la hotbar.\n";
                // std::cout<<static_cast<int>(getItemCategoryFromId(item.id)) << std::endl;
                itemSelect =hotbarIndex;
                itemSelectitem = item;
                // Ajoute ici la logique pour utiliser l'item (exemple : envoyer un paquet au serveur)
            }
        }
    }
}

void GameScreen::render() {
    PROFILE_START("Total_Render");
    
    PROFILE_START("Map_Render");
    window.setView(cameraView);
    clientMap.render(window, cameraView);
    PROFILE_END("Map_Render");
    
    if (nightAlpha > 0.0f) {
        sf::View oldView = window.getView();
        window.setView(window.getDefaultView());

        sf::RectangleShape overlay(sf::Vector2f(window.getSize().x, window.getSize().y));
        overlay.setFillColor(sf::Color(0, 0, 0, static_cast<sf::Uint8>(nightAlpha)));
        window.draw(overlay);

        window.setView(oldView);
    }

    // 🚀 OPTIMISATION : Rendu direct avec lock minimal
    PROFILE_START("Monster_Render");
    {
        std::lock_guard<std::mutex> lock(monstersMutex);
        for (const auto& monster : monsters) {
            if (monster) {
                monster->draw(window);
                // Debug pour zombie ID 1
                if (monster->getId() == 1) {
                    sf::Vector2f zombiePos = monster->getPosition();
                    
                    sf::Text positionText;
                    positionText.setFont(font);
                    positionText.setString("Zombie ID 1: (" + 
                        std::to_string(static_cast<int>(zombiePos.x)) + ", " + 
                        std::to_string(static_cast<int>(zombiePos.y)) + ")");
                    positionText.setCharacterSize(16);
                    positionText.setFillColor(sf::Color::Yellow);

                    sf::Text playertext;
                    playertext.setFont(font);
                    playertext.setString("Player (" + 
                        std::to_string(static_cast<int>(localPlayer->getPosition().x)) + ", " + 
                        std::to_string(static_cast<int>(localPlayer->getPosition().y)) + ")");
                    playertext.setCharacterSize(16);
                    playertext.setFillColor(sf::Color::Yellow);

                    sf::View oldView = window.getView();
                    window.setView(window.getDefaultView());
                    positionText.setPosition(10.f, 10.f);
                    playertext.setPosition(10.f, 30.f);
                    window.draw(positionText);
                    window.draw(playertext);
                    window.setView(oldView);
                }
            }
        }
    }
    PROFILE_END("Monster_Render");

    PROFILE_START("Player_Render");
    for (auto& player : remotePlayers) {
        player.render(window);
    }

    if (localPlayer)
        localPlayer->render(window);
    PROFILE_END("Player_Render");

    PROFILE_START("UI_Render");
    if (inventoryOpen) {
        // Sauvegarde la vue courante (camera)
        sf::View oldView = window.getView();

        // Utilise la vue par défaut (plein écran)
        window.setView(window.getDefaultView());

        ShowInventory(); // Dessine l'inventaire en "vue écran"

        // Restaure la caméra du jeu
        window.setView(oldView);
    }
    if (craftingTableOpen) {
        // Affiche la table de craft
        sf::View oldView = window.getView();
        window.setView(window.getDefaultView());

        showCraftingTable();// Dessine l'inventaire en "vue écran"

        // Restaure la caméra du jeu
        window.setView(oldView);
        
    }
    sf::View oldView = window.getView();
    window.setView(window.getDefaultView());
    renderHotbar();
    window.setView(oldView);
    PROFILE_END("UI_Render");
    
    PROFILE_END("Total_Render");
    
    // Affiche les résultats toutes les 60 frames
    static int frameCount = 0;
    if (++frameCount >= 60) {
        PROFILE_PRINT();
        PROFILE_RESET();
        frameCount = 0;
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
            Player player(i, sf::Vector2f(0.f, 6000.f));
            remotePlayers.push_back(player);
        }
    }
}

void GameScreen::loadMap(std::vector<std::vector<Cell>>& mapData) {
    if (mapData.empty() || mapData[0].empty()) {
        std::cerr << "ERREUR : Map data invalide (vide)\n";
        return;
    }
    
    std::cout << "Chargement map " << mapData.size() << "x" << mapData[0].size() << "\n";
    
    // Charge la map dans ClientMap
    clientMap.loadMap(mapData);
    
    // Vérifie que la map est bien chargée
    auto& loadedMap = clientMap.getMap();
    if (loadedMap.empty() || loadedMap[0].empty()) {
        std::cerr << "ERREUR : Échec du chargement de la map dans ClientMap\n";
        return;
    }
    
    std::cout << "Map chargée avec succès dans ClientMap : " 
              << loadedMap.size() << "x" << loadedMap[0].size() << "\n";
    
    // Initialise d'abord le joueur local
    initPlayer(sf::Vector2f(0.f, 6000.f));
    
    // Vérifie ensuite que l'initialisation a réussi
    
    
    
}

void GameScreen::initPlayer(const sf::Vector2f& spawnPosition) {
    try {
        localPlayer.emplace(id, spawnPosition);
        cameraView.setCenter(spawnPosition);
        std::cout << "Initialisation du joueur local réussie avec ID : " << id << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Erreur lors de l'initialisation du joueur : " << e.what() << std::endl;
    }
}