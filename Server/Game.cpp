#include "Game.hpp"
#include <iostream>

Game::Game(NetworkServer* server)
    : currentPhase(GamePhase::Day), phaseTimer(5.0f),serverMap(), server(server){

    
   
    
    server->sendMap(serverMap.getMap());

}



void Game::update(float deltaTime) {
    

    phaseTimer -= deltaTime;
    if (phaseTimer <= 0.0f) {
        std::cout<< "Switching phase...\n";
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




sf::Vector2f Game::cartesianToIsometric(int x, int y) {
    return {
        (x - y) * (TILE_WIDTH*SCALE / 2.f),
        (x + y) * (TILE_VISIBLE_HEIGHT*SCALE / 2.f)
    };
}
sf::Vector2i Game::isometricToCartesian(float isoX, float isoY) {
    float halfTileWidth = TILE_WIDTH * SCALE / 2.f;
    float halfTileHeight = TILE_VISIBLE_HEIGHT * SCALE / 2.f;

    float x = (isoY / halfTileHeight + isoX / halfTileWidth) / 2.f;
    float y = (isoY / halfTileHeight - isoX / halfTileWidth) / 2.f;

    return { static_cast<int>(std::floor(x)+1), static_cast<int>(std::floor(y)+1) };
}


void Game::handleCollect(uint8_t playerId, sf::Vector2i tilePos, uint8_t itemId, ItemCategory categoryItem) {
    auto& map = getMap();
    auto& playerInfo = server->getPlayerInfo(playerId);
    Cell& cell = map.getCell(tilePos.x, tilePos.y);
    Tile* topTile = const_cast<Tile*>(cell.getTopTile()); // Non const pour pouvoir modifier
    std::cout<<static_cast<int>(topTile->type);
    if (!topTile) return;
    

    sf::Vector2i playerTilePos = isometricToCartesian(playerInfo.position.x, playerInfo.position.y);
    int dx = playerTilePos.x - tilePos.x;
    int dy = playerTilePos.y - tilePos.y;
    int distance = std::abs(dx) + std::abs(dy); // distance de Manhattan

    // Définir la distance maximale autorisée (ex: 2 tuiles)
    constexpr int maxDistance = 2;

    if (distance > maxDistance) {
        std::cout << "Tile too far to collect.\n";
        return;
    }
    
    
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(3, 6);
    std::cout<<static_cast<int>(categoryItem) << " " << static_cast<int>(itemId) << "\n";
    // Tuile intouchable
    // if (topTile->hp == 65535) return;


    // Appliquer les dégâts selon l'outil et le type de tuile
    switch (static_cast<int>(topTile->type)) {
        case static_cast<int>(TileType::Tree):
            if (getItemCategoryFromId(itemId) == ItemCategory::Axe) {
                topTile->hp = (topTile->hp > 50) ? topTile->hp - 50 : 0;
            } else {
                topTile->hp = (topTile->hp > 25) ? topTile->hp - 25 : 0;
                
            }
            break;
        case static_cast<int>(TileType::Rock):
            if (getItemCategoryFromId(itemId) == ItemCategory::Pickaxe) {
                topTile->hp = (topTile->hp > 50) ? topTile->hp - 50 : 0;
            } else {
                std::cout << "You need a pickaxe to collect from this rock.\n";
                return;
            }
            break;
        case static_cast<int>(TileType::CraftingTable):
            topTile->hp =0;
            break;
        default:
            std::cout << "Cannot collect from this tile type.\n";
            return;
    }
   
    // Si la tuile n’est pas encore détruite → ne rien récolter
    if (topTile->hp > 0) return;

    // Ajoute l'objet à l'inventaire du joueur
    
    uint8_t tileId = static_cast<uint8_t>(topTile->type);
    uint8_t quantity = 1;

    switch (static_cast<TileType>(tileId)) {
        case TileType::Tree:
        case TileType::Rock:
            quantity = static_cast<uint8_t>(distrib(gen));
            break;
        default:
            quantity = 1;
            break;
    }

    ItemCategory dropCategory = getItemCategoryFromId(tileId);
    Item newItem(tileId, quantity, dropCategory);
    playerInfo.inventory.addItem(newItem);

    // Supprimer la tuile (si ce n’est pas le sol)
    cell.removeTopTileIfNotGround();
    
    // Sync inventaire
    auto inventoryPacket = createInventorySyncPacket(playerInfo.inventory);
    server->sendToPlayer(playerId, inventoryPacket);

    // Sync carte
    auto mapUpdatePacket = createMapUpdatePacket(tilePos.x, tilePos.y, cell);
    server->broadcast(mapUpdatePacket);
}


void Game::handlePlaceTile(uint8_t playerId, sf::Vector2i tilePos, uint8_t itemId){

    
    auto& playerInfo = server->getPlayerInfo(playerId);
    
    if (playerInfo.inventory.hasItem(static_cast<ItemId>(itemId), 1)){
        playerInfo.inventory.removeItem(static_cast<ItemId>(itemId), 1); // Retire un item de l'inventaire
        Tile tile(static_cast<TileType>(itemId), false,100); // Crée une nouvelle tuile avec le type donné

        serverMap.placeTile(tilePos.x, tilePos.y, tile); // Place la tuile sur la carte

        auto inventoryPacket = createInventorySyncPacket(playerInfo.inventory);
        server->sendToPlayer(playerId,inventoryPacket);

        // Synchronise la carte avec tous les clients
        auto mapUpdatePacket = createMapUpdatePacket(tilePos.x, tilePos.y, serverMap.getCell(tilePos.x, tilePos.y));
        server->broadcast(mapUpdatePacket);
    }
    


}

void Game::handleCraft(uint8_t playerId, ItemId craftedItem) {
   
    
    auto& playerInfo = server->getPlayerInfo(playerId);
    if (playerInfo.inventory.canCraft(craftedItem)) {
        // Retire les ingrédients nécessaires de l'inventaire
        playerInfo.inventory.removeIngredientsForCraft(craftedItem);
        // Ajoute l'objet crafté à l'inventaire
        switch(craftedItem){
            case ItemId::CraftingTable:
            case ItemId::WoodenPickaxe:
            case ItemId::WoodenAxe:
            case ItemId::WoodenSword:
                playerInfo.inventory.addItem(Item(static_cast<uint8_t>(craftedItem), static_cast<uint8_t>(1), getItemCategoryFromId(static_cast<uint8_t>(craftedItem))));
                break;
            default:
                std::cout << "Unknown crafted item: " << static_cast<int>(craftedItem) << "\n";
                return;



        }


        // if (craftedItem == ItemId::CraftingTable) {
        //     playerInfo.inventory.addItem(Item(static_cast<uint8_t>(craftedItem), static_cast<uint8_t>(1),ItemCategory::Block));
        // } else if (craftedItem == ItemId::WoodenPickaxe) {
        //     playerInfo.inventory.addItem(Item(static_cast<uint8_t>(craftedItem), static_cast<uint8_t>(1), ItemCategory::Pickaxe));
        // }
        // playerInfo.inventory.addItem(Item(static_cast<uint8_t>(craftedItem),static_cast<uint8_t>(1) ));
        
        // Synchronise l'inventaire avec tous les clients
        auto inventoryPacket = createInventorySyncPacket(playerInfo.inventory);
        server->sendToPlayer(playerId, inventoryPacket);
        
        // Optionnel : Informer les autres joueurs du craft
        // std::cout << "Player " << static_cast<int>(playerId) << " crafted item " << static_cast<int>(craftedItem) << ".\n";
    } else {
        std::cout << "Player " << static_cast<int>(playerId) << " tried to craft item " << static_cast<int>(craftedItem) 
                  << " but does not have the required ingredients.\n";
    }
}


void Game::switchPhase() {
    if (currentPhase == GamePhase::Day) {
        currentPhase = GamePhase::Night;
    } else {
        currentPhase = GamePhase::Day;
    }
    auto phasePacket = createPhasePacket(currentPhase);
    server->broadcast(phasePacket);

    phaseTimer = 5.0f;
    std::cout << "Phase switched to " << (currentPhase == GamePhase::Day ? "Day" : "Night") << ".\n";
}
