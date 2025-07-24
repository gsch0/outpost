#pragma once

#include <SFML/Graphics.hpp>
#include <thread>
#include <atomic>
#include "GameState.hpp"
#include "NetworkClient.hpp"
#include <vector>
#include "Player.hpp"
#include <string>
#include <chrono>
#include "Player.hpp"
#include "ClientMap.hpp"
#include <optional>
#include "../Network/Inventory.hpp"

// struct PlayerInfo {
//     Player player;
// };

struct ItemDrawInfo {
    const Item* item;
    sf::Vector2f position;
};

class NetworkClient;
class GameScreen {
public:
    GameScreen(sf::RenderWindow& window, std::atomic<bool>& networkRunning, GameState& state, NetworkClient* clientPtr,int playerId);
    ~GameScreen();

    void handleEvent(sf::Event& event);
    void update();
    void render();
    void fillRemotedPlayer(int nbrePlayer);
    void loadMap(std::vector<std::vector<Cell>>& mapData) ;
    void updatePlayerPosition(int id, const sf::Vector2f& position);
    void initPlayer(const sf::Vector2f& spawnPosition);
    void ShowInventory();
    void handleClick(const sf::Vector2f& clickPos,bool isRightClick = false);
    void assignItemToHotbar(int hotbarIndex, size_t inventoryIndex);
    void renderHotbar();
    void showCraftingTable();
    int getHotbarSlotIndexAtPosition(const sf::Vector2f& pos) const;
    
    std::optional<Item> getClickedItem(
        const Inventory& inventory,
        sf::Vector2f mousePos,
        std::function<sf::Vector2f(size_t)> getSlotPosition,
        float slotSize
    );
    sf::Vector2f getSlotPosition(size_t index) const;
    size_t getInventorySlotIndexAtPosition(const sf::Vector2f& pos) const;
    std::optional<Player>& getLocalPlayer() {
        return localPlayer;
    }
    ClientMap& getClientMap() {
        return clientMap;
    }
    void useHotbarItem(int hotbarIndex);
    
private:
    sf::RenderWindow& window;
    bool inventoryOpen = false;
    std::atomic<bool>& networkRunning;
    GameState& gameState;
    NetworkClient* client = nullptr;
    int id;
    std::vector<Player> remotePlayers;
    std::optional<Player> localPlayer;
    sf::Font font;
    bool windowHasFocus = false;
    std::chrono::steady_clock::time_point lastSendTime = std::chrono::steady_clock::now();
    std::vector<std::vector<Tile>> map;
    ClientMap clientMap;
    sf::View cameraView;
    sf::Texture itemTexture;
    sf::Clock clickCooldownClock;
    bool canClick = true;
    float clickCooldown = 0.3f;
    int itemSelect = 0; // Index of the selected item in the hotbar
    Item draggedItem;
    int draggedFromIndex = -1;
    sf::Vector2f dragOffset;
    bool isDragging = false;
    Item itemSelectitem;
    float slotSize = 48.f;
    bool craftingTableOpen = false;
    sf::Clock dragDropCooldownClock;
    float dragDropCooldown = 0.2f; 
};
