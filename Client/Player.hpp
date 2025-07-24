#pragma once
#include <SFML/Graphics.hpp>
#include "NetworkClient.hpp"
#include "../Network/MoveType.hpp"
#include "ClientMap.hpp"
#include <cmath>
#include <cmath>
#include "Constant.hpp"
#include "IsoUtils.hpp"
#include "../Network/Inventory.hpp"


struct HotbarSlot {
    size_t inventoryIndex = SIZE_MAX; // Index du slot dans l'inventaire (SIZE_MAX = aucun lien)
    bool isEmpty() const { return inventoryIndex == SIZE_MAX; }
};

class Hotbar {
public:
    static const int SLOT_COUNT = 5; // Nombre de slots dans la hotbar
    std::array<HotbarSlot, SLOT_COUNT> slots;

    void assignSlotToHotbar(int hotbarIndex, size_t inventoryIndex) {
        if (hotbarIndex >= 0 && hotbarIndex < SLOT_COUNT) {
            slots[hotbarIndex].inventoryIndex = inventoryIndex;
        }
    }

    void removeSlotFromHotbar(int hotbarIndex) {
        if (hotbarIndex >= 0 && hotbarIndex < SLOT_COUNT) {
            slots[hotbarIndex].inventoryIndex = SIZE_MAX;
        }
    }

    const HotbarSlot& getSlot(int hotbarIndex) const {
        return slots[hotbarIndex];
    }
};


class Player {
public:
    Player(int id, sf::Vector2f position);

    void update(); // logique du joueur
    void render(sf::RenderWindow& window); // affichage du joueur

    int getId() const;
    void setPositionLerp(sf::Vector2f pos);
    sf::Vector2f getPosition() const;
    void move(sf::Vector2f delta);
    void handleInput(const ClientMap& map,sf::RenderWindow& window);
    std::vector<MoveType> getMoves() const;
    void clearMoves();
    
    void setMoves(const std::vector<MoveType>& newMoves);
    Hotbar hotbar;
    bool isColliding(sf::Vector2f nextPos, const ClientMap& map);
    void setInventory(const Inventory& inventory);
    Inventory& getInventory(){
        return inventory;
    }
private:
    Inventory inventory;
    sf::Vector2f targetPosition; // Position cible pour l'interpolation
    int id;
    std::vector<MoveType> moves;
    static sf::Texture playerTexture;
    sf::Sprite playerSprite;
    sf::CircleShape  debugOrigin;
    float speed = 3.f;
    
    bool spawn = true; // Indique si le joueur est en spawn
    MoveType lastDirection = MoveType::Down;
    
};
