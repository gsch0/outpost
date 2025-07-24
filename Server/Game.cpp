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


void Game::handleCollect(uint8_t playerId, sf::Vector2i tilePos) {
    auto& map = getMap();
    Cell& cell = map.getCell(tilePos.x, tilePos.y);
    const Tile* topTile = cell.getTopTile();
    static std::random_device rd;
    static std::mt19937 gen(rd()); // Mersenne Twister
    std::uniform_int_distribution<> distrib(3, 6);
    // if (!topTile || !topTile->isCollectable()) {
    //     std::cout << "Tuile non collectable : (" << tilePos.x << ", " << tilePos.y << ")\n";
    //     return;
    // }

    // Ajoute l'objet à l'inventaire du joueur
    auto& playerInfo = server->getPlayerInfo(playerId);
    uint8_t itemId = static_cast<uint8_t>(topTile->type);
    uint8_t quantity = 1;
    switch (static_cast<TileType>(itemId)) {
        case TileType::Tree:
        case TileType::Rock:
            quantity = static_cast<uint8_t>(distrib(gen));
            break;
        default:
            quantity = 1; // Pour les autres types, on prend une seule unité
            break;
    }
   
    ItemCategory category = getItemCategoryFromId(itemId);

    Item newItem(itemId, quantity, category);

    playerInfo.inventory.addItem(newItem);
    
    // Retire l'objet de la carte
    cell.removeTopTileIfNotGround();
    // map.showMap();
    // std::cout << "Collecte réussie par le joueur " << static_cast<uint8_t>(playerId) 
    //           << " à la position (" << tilePos.x << ", " << tilePos.y << ")\n";

    // Synchronise l'inventaire avec tous les clients
    auto inventoryPacket = createInventorySyncPacket(playerInfo.inventory);
    server->sendToPlayer(playerId,inventoryPacket);
    
    // Optionnel : Synchroniser la carte avec les autres clients
    auto mapUpdatePacket = createMapUpdatePacket(tilePos.x, tilePos.y, cell);
    server->broadcast(mapUpdatePacket);
}


void Game::handlePlaceTile(uint8_t playerId, sf::Vector2i tilePos, uint8_t itemId){

    
    std::cout<<"test place tile"<<std::endl;
    auto& playerInfo = server->getPlayerInfo(playerId);
    if (playerInfo.inventory.hasItem(static_cast<ItemId>(itemId), 1)){
        playerInfo.inventory.removeItem(static_cast<ItemId>(itemId), 1); // Retire un item de l'inventaire
        playerInfo.inventory.printInventory(); // Affiche l'inventaire pour le débogage
        Tile tile(static_cast<TileType>(itemId), false); // Crée une nouvelle tuile avec le type donné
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
        
        playerInfo.inventory.addItem(Item(static_cast<uint8_t>(craftedItem),static_cast<uint8_t>(1) ));
        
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
    phaseTimer = 60.0f;
    std::cout << "Phase switched to " << (currentPhase == GamePhase::Day ? "Day" : "Night") << ".\n";
}
