#include "PacketUtils.hpp"




PacketType getPacketType(const uint8_t* data, size_t size) {
    if (size < 1) return PacketType::Unknown; // Pas assez de données
    return static_cast<PacketType>(data[0]); // Le premier octet désigne le type
}

std::vector<uint8_t> createIdPacket(uint8_t id) {
    std::vector<uint8_t> packet(sizeof(uint8_t) + sizeof(uint8_t)); // 1 octet pour type + 1 pour id
    packet[0] = static_cast<uint8_t>(PacketType::IdPacket);
    std::memcpy(&packet[1], &id, sizeof(uint8_t)); // copier id à partir du 2e octet
    return packet;
}

std::vector<uint8_t> createStartGamePacket(uint8_t nbrePlayer) {
    std::vector<uint8_t> packet(sizeof(uint8_t) + sizeof(uint8_t)); // 1 octet pour type + 1 pour id
    packet[0] = static_cast<uint8_t>(PacketType::StartGame);
    std::memcpy(&packet[1], &nbrePlayer, sizeof(uint8_t)); // copier id à partir du 2e octet
    return packet;
}

// Fonction pour décoder un packet contenant un ID
// Retourne true si succès, false sinon (ex: mauvaise taille, 9uvais type)
std::optional<uint8_t> decodeIdPacket(const uint8_t* data, size_t size) {
    if (size < 1 + sizeof(uint8_t)) return std::nullopt; // trop petit
    if (data[0] != static_cast<uint8_t>(PacketType::IdPacket)) return std::nullopt; // mauvais type

    uint8_t id;
    std::memcpy(&id, &data[1], sizeof(uint8_t));
    return id;
}
std::optional<uint8_t> decodeStartGamePacket(const uint8_t* data, size_t size) {
    if (size < 1 + sizeof(uint8_t)) return std::nullopt;
    if (data[0] != static_cast<uint8_t>(PacketType::StartGame)) return std::nullopt;

    uint8_t nbrePlayer;
    std::memcpy(&nbrePlayer, &data[1], sizeof(uint8_t));
    return nbrePlayer;
}

std::vector<uint8_t> createMovesPacket(uint8_t playerId, const std::vector<MoveType>& moves) {
    std::vector<uint8_t> packet;
    packet.reserve(3 + moves.size()); // 1 byte type + 1 byte playerId + 1 byte movesCount + moves

    packet.push_back(static_cast<uint8_t>(PacketType::Movement)); // type du packet
    packet.push_back(playerId);                                   // id du joueur
    packet.push_back(static_cast<uint8_t>(moves.size()));         // nombre de mouvements

    for (MoveType move : moves) {
        packet.push_back(static_cast<uint8_t>(move));             // ajoute chaque move en uint8_t
    }
    return packet;
}
std::optional<std::pair<uint8_t, std::vector<MoveType>>> decodeMovesPacket(const uint8_t* data, size_t size) {
    if (size < 3) return std::nullopt; // Besoin d'au moins type + playerId + movesCount

    if (static_cast<PacketType>(data[0]) != PacketType::Movement)
        return std::nullopt;

    uint8_t playerId = data[1];
    uint8_t movesCount = data[2];

    if (size < 3 + movesCount) return std::nullopt; // Vérifie la taille

    std::vector<MoveType> moves;
    moves.reserve(movesCount);
    for (size_t i = 0; i < movesCount; ++i) {
        moves.push_back(static_cast<MoveType>(data[3 + i]));
    }

    return std::make_pair(playerId, moves);
}
void printMapDataPacket(const std::vector<uint8_t>& packet) {
    std::cout << "Map Packet (" << packet.size() << " bytes): ";

    size_t i = 0;
    size_t size = packet.size();
    size_t nbtuiles = packet[3];
    // Affichage brut avec chaque nbTuiles en rouge
    while (i < size) {
        // On affiche normalement les 3 premiers octets (type, width, height)
        if (i < 3) {
            std::cout << static_cast<int>(packet[i]) << " ";
            ++i;
            continue;
        }
        if(i<4){
            std::cout << "\033[31m" << static_cast<int>(packet[i]) << "\033[0m ";
            ++i;
            continue;
        }
        if (nbtuiles==0){
            std::cout << "\033[31m" << static_cast<int>(packet[i]) << "\033[0m ";
            nbtuiles =packet[i];
        }
        else
        {
            std::cout << static_cast<int>(packet[i]) << " ";
            nbtuiles--;
        }
        
        i++;
        
    }

    std::cout << "\n";
}


std::vector<uint8_t> createMapDataPacket(const std::vector<uint8_t>& serializedMap) {
    std::vector<uint8_t> packet;
    packet.push_back(static_cast<uint8_t>(PacketType::Map)); // Identifiant du paquet
    packet.insert(packet.end(), serializedMap.begin(), serializedMap.end());
     // Affiche les données du paquet pour le débogage
    // printMapDataPacket(packet);
    return packet;
}


bool isWalkableFromType(uint8_t type) {
    return (type != static_cast<uint8_t>(TileType::Rock) && type != static_cast<uint8_t>(TileType::Tree));
}

std::vector<std::vector<Cell>> decodeMapPacket(const std::vector<uint8_t>& data) {
    
    if (data.size() < 2) return {};

    uint8_t width = data[1];
    uint8_t height = data[2];

    std::vector<std::vector<Cell>> map(height, std::vector<Cell>(width));

    size_t index = 3;
    for (uint8_t y = 0; y < height; ++y) {
        for (uint8_t x = 0; x < width; ++x) {
            if (index >= data.size()) return {}; // sécurité
            uint8_t numTiles = data[index++];

            Cell cell;
            for (uint8_t i = 0; i < numTiles; ++i) {
                if (index >= data.size()) return {}; // sécurité
                Tile tile;
                tile.type = data[index++];
                tile.isWalkable = isWalkableFromType(tile.type);
                cell.tiles.push_back(tile);
            }

            map[y][x] = cell;
        }
    }

    return map;
}



std::vector<uint8_t> createPositionPacket(uint8_t playerId, const sf::Vector2f& position) {
    std::vector<uint8_t> packet;
    packet.push_back(static_cast<uint8_t>(PacketType::PlayerPosition));
    packet.push_back(playerId);
    packet.resize(packet.size() + sizeof(float) * 2); // Ajoute de l'espace pour x et y
    std::memcpy(&packet[2], &position.x, sizeof(float));
    std::memcpy(&packet[2 + sizeof(float)], &position.y, sizeof(float));
    return packet;
}

std::optional<std::pair<uint8_t, sf::Vector2f>> decodePositionPacket(const uint8_t* data, size_t size) {
    if (size < 1 + 1 + sizeof(float) * 2) return std::nullopt; // Besoin de type + playerId + x + y

    if (data[0] != static_cast<uint8_t>(PacketType::PlayerPosition)) return std::nullopt;

    uint8_t playerId = data[1];
    sf::Vector2f position;
    std::memcpy(&position.x, &data[2], sizeof(float));
    std::memcpy(&position.y, &data[2 + sizeof(float)], sizeof(float));

    return std::make_pair(playerId, position);
}

std::vector<uint8_t> createInventorySyncPacket(const Inventory& inventory) {
    std::vector<uint8_t> packet;
    packet.push_back(static_cast<uint8_t>(PacketType::INVENTORY_SYNC));
    packet.push_back(static_cast<uint8_t>(inventory.getSize())); // Taille de l'inventaire

    for (size_t i = 0; i < inventory.getSize(); ++i) {
        const auto& slot = inventory.getSlot(i);
        if (slot.has_value()) {
            packet.push_back(slot->id);
            packet.push_back(slot->quantity);
        } else {
            packet.push_back(0); // 0 = aucun item
            packet.push_back(0); // quantité nulle
        }
    }

    return packet;
}

std::optional<Inventory> decodeInventorySyncPacket(const uint8_t* data, size_t size) {
    if (size < 2) return std::nullopt;

    if (data[0] != static_cast<uint8_t>(PacketType::INVENTORY_SYNC)) return std::nullopt;

    uint8_t inventorySize = data[1];
    size_t expectedSize = 2 + inventorySize * 2;
    if (size < expectedSize) return std::nullopt;

    Inventory inventory(inventorySize);  // Initialise avec le bon nombre de slots

    size_t index = 2;
    for (size_t i = 0; i < inventorySize; ++i) {
        uint8_t itemId = data[index++];
        uint8_t quantity = data[index++];
        if (itemId != 0 && quantity > 0) {
            inventory.setSlot(i, Item(itemId, quantity));
        }
    }

    return inventory;
}


std::vector<uint8_t> createCollectPacket(uint8_t playerId,TileType type, const sf::Vector2i& tile) {
    std::vector<uint8_t> packet;
    packet.push_back(static_cast<uint8_t>(PacketType::Collect));
    packet.push_back(playerId);
    packet.push_back(static_cast<uint8_t>(type));
    packet.push_back(static_cast<uint8_t>(tile.x));
    packet.push_back(static_cast<uint8_t>(tile.y));
    return packet;
}

std::optional<std::pair<uint8_t, sf::Vector2f>> decodeCollectPacket(const uint8_t* data, size_t size) {
    if (size < 1 + 1 + 1 + 2) return std::nullopt; // Besoin de type + playerId + tileType + x + y

    if (data[0] != static_cast<uint8_t>(PacketType::Collect)) return std::nullopt;

    uint8_t playerId = data[1];
    TileType tileType = static_cast<TileType>(data[2]);
    sf::Vector2i tile;
    tile.x = data[3];
    tile.y = data[4];

    return std::make_pair(playerId, sf::Vector2f(tile));
}

std::vector<uint8_t> createMapUpdatePacket(uint8_t x, uint8_t y, const Cell& cell) {
    std::vector<uint8_t> packet;
    packet.push_back(static_cast<uint8_t>(PacketType::MapUpdate)); // Type du paquet
    packet.push_back(x);  // Position X
    packet.push_back(y);  // Position Y

    packet.push_back(static_cast<uint8_t>(cell.tiles.size())); // Nombre de tuiles

    for (const Tile& tile : cell.tiles) {
        packet.push_back(static_cast<uint8_t>(tile.type)); // Ajoute le type de chaque tuile
    }

    return packet;
}

std::optional<std::tuple<uint8_t, uint8_t, Cell>> decodeMapUpdatePacket(const uint8_t* data, size_t size) {
    if (size < 4) return std::nullopt; // type + x + y + nbTuiles

    if (data[0] != static_cast<uint8_t>(PacketType::MapUpdate)) return std::nullopt;

    uint8_t x = data[1];
    uint8_t y = data[2];
    uint8_t numTiles = data[3];

    if (size < 4 + numTiles) return std::nullopt; // Vérifie qu'il y a assez de données

    Cell cell;
    for (size_t i = 0; i < numTiles; ++i) {
        Tile tile;
        tile.type = data[4 + i];
        tile.isWalkable = isWalkableFromType(tile.type);
        cell.tiles.push_back(tile);
    }

    return std::make_tuple(x, y, cell);
}

std::vector<uint8_t> createCraftPacket(uint8_t playerId,ItemId itemId) {
    std::vector<uint8_t> packet;
    packet.push_back(static_cast<uint8_t>(PacketType::Craft)); // Type du paquet
    packet.push_back(static_cast<uint8_t>(playerId));
    packet.push_back(static_cast<uint8_t>(itemId)); // Ajoute l'ID de l'item
    return packet;
}

std::optional<std::pair<uint8_t, ItemId>> decodeCraftPacket(const uint8_t* data, size_t size)
{
    if (size < 3) return std::nullopt;

    if (data[0] != static_cast<uint8_t>(PacketType::Craft)) return std::nullopt;

    uint8_t playerId = data[1];
    ItemId itemId = static_cast<ItemId>(data[2]);

    return std::make_pair(playerId, itemId);
}

std::vector<uint8_t> createInventoryMovePacket(uint8_t playerId, size_t fromIndex, size_t toIndex) {
    std::vector<uint8_t> packet;
    packet.push_back(static_cast<uint8_t>(PacketType::InventoryMove));
    packet.push_back(playerId);
    packet.push_back(static_cast<uint8_t>(fromIndex));
    packet.push_back(static_cast<uint8_t>(toIndex));
    return packet;
}
std::optional<std::pair<uint8_t, std::pair<size_t, size_t>>> decodeInventoryMovePacket(const uint8_t* data, size_t size) {
    if (size < 4) return std::nullopt; // Besoin de type + playerId + fromIndex + toIndex

    if (data[0] != static_cast<uint8_t>(PacketType::InventoryMove)) return std::nullopt;

    uint8_t playerId = data[1];
    size_t fromIndex = static_cast<size_t>(data[2]);
    size_t toIndex = static_cast<size_t>(data[3]);

    return std::make_pair(playerId, std::make_pair(fromIndex, toIndex));
}
std::vector<uint8_t> createPlaceTilePacket(uint8_t playerId, const sf::Vector2i& tile, uint8_t itemId) {
    std::vector<uint8_t> packet;
    packet.push_back(static_cast<uint8_t>(PacketType::PlaceTile)); // Type du paquet
    packet.push_back(playerId);
    packet.push_back(static_cast<uint8_t>(itemId)); // ID de l'item à placer
    packet.push_back(static_cast<uint8_t>(tile.x)); // Position X
    packet.push_back(static_cast<uint8_t>(tile.y)); // Position Y
    return packet;
}
std::optional<std::pair<uint8_t, sf::Vector2i>> decodePlaceTilePacket(const uint8_t* data, size_t size) {
    if (size < 5) return std::nullopt; // Besoin de type + playerId + itemId + x + y

    if (data[0] != static_cast<uint8_t>(PacketType::PlaceTile)) return std::nullopt;

    uint8_t playerId = data[1];
    uint8_t itemId = data[2]; // ID de l'item
    sf::Vector2i tile;
    tile.x = data[3];
    tile.y = data[4];

    return std::make_pair(playerId, tile);
}
