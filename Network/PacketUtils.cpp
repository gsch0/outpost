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


std::vector<uint8_t> createMapdataPacket(const std::vector<std::vector<Cell>>& map) {
    std::vector<uint8_t> packet;
    if (map.empty() || map[0].empty()) return packet;
   
    packet.push_back(static_cast<uint8_t>(PacketType::Map));//type
    packet.push_back(static_cast<uint8_t>(map.size()));//height
    packet.push_back(static_cast<uint8_t>(map[0].size()));//width
    for (const auto& row : map) {
        for (const auto& cell : row) {
            uint8_t numTiles = static_cast<uint8_t>(cell.tiles.size());
            packet.push_back(numTiles); // Nombre de tuiles dans la cellule

            for (const Tile& tile : cell.tiles) {
                packet.push_back(tile.type); // Type de tuile
                packet.push_back(tile.isWalkable ? 1 : 0); // Walkable
                packet.push_back(static_cast<uint8_t>(tile.hp & 0xFF)); // HP (octet bas)
                packet.push_back(static_cast<uint8_t>((tile.hp >> 8) & 0xFF)); // HP (octet haut)
                uint8_t hpLow = static_cast<uint8_t>(tile.hp & 0xFF);
                uint8_t hpHigh = static_cast<uint8_t>((tile.hp >> 8) & 0xFF);

                // std::cout << "Tile type: " << static_cast<int>(tile.type)
                //         << ", Walkable: " << (tile.isWalkable ? 1 : 0)
                //         << ", HP (low): " << static_cast<int>(hpLow)
                //         << ", HP (high): " << static_cast<int>(hpHigh)
                //         << ", HP (full): " << tile.hp << "\n";
            }
        }
    }

    

    return packet;
}

std::vector<std::vector<Cell>> decodeMapDataPacket(const std::vector<uint8_t>& packet) {
    std::vector<std::vector<Cell>> map;

    if (packet.empty() || packet[0] != static_cast<uint8_t>(PacketType::Map)) {
        std::cerr << "Invalid or empty packet.\n";
        return map;
    }

    size_t index = 1; // Skip PacketType

    if (packet.size() < index + 2) {
        std::cerr << "Packet too short.\n";
        return map;
    }

    uint8_t height = packet[index++];
    uint8_t width = packet[index++];

    map.resize(height, std::vector<Cell>(width));

    for (uint8_t y = 0; y < height; ++y) {
        for (uint8_t x = 0; x < width; ++x) {
            if (index >= packet.size()) {
                std::cerr << "Unexpected end of packet while reading numTiles.\n";
                return map;
            }

            uint8_t numTiles = packet[index++];

            for (uint8_t i = 0; i < numTiles; ++i) {
                if (index + 3 >= packet.size()) {
                    std::cerr << "Unexpected end of packet while reading tile.\n";
                    return map;
                }

                Tile tile;
                tile.type = packet[index++];
                tile.isWalkable = (packet[index++] != 0);

                uint8_t hpLow = packet[index++];
                uint8_t hpHigh = packet[index++];
                tile.hp = static_cast<uint16_t>(hpLow | (hpHigh << 8));

                map[y][x].tiles.push_back(tile);

                // std::cout << "Decoded tile at (" << static_cast<int>(x) << "," << static_cast<int>(y) << "): "
                //           << "Type: " << static_cast<int>(tile.type)
                //           << ", Walkable: " << tile.isWalkable
                //           << ", HP: " << tile.hp << "\n";
            }
        }
    }

    return map;
}


bool isWalkableFromType(uint8_t type) {
    return (type != static_cast<uint8_t>(TileType::Rock) && type != static_cast<uint8_t>(TileType::Tree));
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
            packet.push_back(static_cast<uint8_t>(slot->category));
        } else {
            packet.push_back(0); // 0 = aucun item
            packet.push_back(0); // quantité nulle
            packet.push_back(0);        }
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
        ItemCategory category = static_cast<ItemCategory>(data[index++]);
        if (itemId != 0 && quantity > 0) {
            inventory.setSlot(i, Item(itemId, quantity,category));
        }
    }

    return inventory;
}


std::vector<uint8_t> createCollectPacket(uint8_t playerId,TileType type, const sf::Vector2i& tile,Item itemSelectitem) {
    std::vector<uint8_t> packet;
    packet.push_back(static_cast<uint8_t>(PacketType::Collect));
    packet.push_back(playerId);
    packet.push_back(static_cast<uint8_t>(type));
    packet.push_back(static_cast<uint8_t>(tile.x));
    packet.push_back(static_cast<uint8_t>(tile.y));
    packet.push_back(itemSelectitem.id);
    packet.push_back(static_cast<uint8_t>(itemSelectitem.category)); // Quantité de l'item collecté
    return packet;
}



std::optional<CollectPacketData> decodeCollectPacket(const uint8_t* data, size_t size) {
    // Vérifie que la taille est au moins celle nécessaire (type + playerId + tileType + x + y + itemId)
    if (size < 6) return std::nullopt;

    if (data[0] != static_cast<uint8_t>(PacketType::Collect))
        return std::nullopt;

    CollectPacketData result;
    result.playerId = data[1];
    result.tileType = static_cast<TileType>(data[2]);
    result.tilePos.x = data[3];
    result.tilePos.y = data[4];

    // Ici on décode juste l'id de l'item, quantité et autres champs sont par défaut
    result.itemUsed.id = data[5];
    result.itemUsed.category = static_cast<ItemCategory>(data[6]);
    

    return result;
}


std::vector<uint8_t> createMapUpdatePacket(uint8_t x, uint8_t y, const Cell& cell) {
    std::vector<uint8_t> packet;
    packet.push_back(static_cast<uint8_t>(PacketType::MapUpdate)); // Type du paquet
    packet.push_back(x);  // Position X
    packet.push_back(y);  // Position Y

    packet.push_back(static_cast<uint8_t>(cell.tiles.size())); // Nombre de tuiles

    for (const Tile& tile : cell.tiles) {
        packet.push_back(tile.type);                        // Type
        packet.push_back(tile.isWalkable ? 1 : 0);          // Walkable
        packet.push_back(tile.hp & 0xFF);                   // HP (octet bas)
        packet.push_back((tile.hp >> 8) & 0xFF);            // HP (octet haut)
    }

    return packet;
}


std::optional<std::tuple<uint8_t, uint8_t, Cell>> decodeMapUpdatePacket(const uint8_t* data, size_t size) {
    if (size < 4) return std::nullopt; // type + x + y + nbTuiles

    if (data[0] != static_cast<uint8_t>(PacketType::MapUpdate)) return std::nullopt;

    uint8_t x = data[1];
    uint8_t y = data[2];
    uint8_t numTiles = data[3];

    size_t expectedSize = 4 + numTiles * 4; // 4 octets par tuile
    if (size < expectedSize) return std::nullopt;

    Cell cell;
    for (size_t i = 0; i < numTiles; ++i) {
        size_t index = 4 + i * 4;
        Tile tile;
        tile.type = data[index];
        tile.isWalkable = data[index + 1] != 0;
        tile.hp = static_cast<uint16_t>(data[index + 2]) | (static_cast<uint16_t>(data[index + 3]) << 8);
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


std::vector<uint8_t> createPhasePacket(GamePhase phase) {
    std::vector<uint8_t> packet;
    packet.push_back(static_cast<uint8_t>(PacketType::GamePhase));
    packet.push_back(static_cast<uint8_t>(phase)); // Envoie le type de phase
    return packet;
}

std::optional<GamePhase> decodePhasePacket(const uint8_t* data, size_t size) {
    if (size < 2) return std::nullopt; // Besoin de type + phase

    if (data[0] != static_cast<uint8_t>(PacketType::GamePhase)) return std::nullopt;

    GamePhase phase = static_cast<GamePhase>(data[1]);
    return phase;
}
void printMonsterPacket(const std::vector<uint8_t>& packet) {
    if (packet.size() < 2 || packet[0] != static_cast<uint8_t>(PacketType::MonsterData)) {
        std::cout << "Invalid or empty packet.\n";
        return;
    }

    size_t index = 1;
    uint8_t count = packet[index++];
    std::cout << "PacketType: MonsterData\n";
    std::cout << "Monster count: " << static_cast<int>(count) << "\n";

    for (uint8_t i = 0; i < count; ++i) {
        if (index + 1 + sizeof(float)*2 + sizeof(int) > packet.size()) {
            std::cout << "Packet too short for monster #" << static_cast<int>(i) << "\n";
            break;
        }

        uint8_t type = packet[index++];
        float x, y;
        int health;

        std::memcpy(&x, &packet[index], sizeof(float)); index += sizeof(float);
        std::memcpy(&y, &packet[index], sizeof(float)); index += sizeof(float);
        std::memcpy(&health, &packet[index], sizeof(int)); index += sizeof(int);

        std::cout << "Monster #" << static_cast<int>(i) << "\n";
        std::cout << "  Type   : " << static_cast<int>(type) << "\n";
        std::cout << "  Pos    : (" << x << ", " << y << ")\n";
        std::cout << "  Health : " << health << "\n";
    }
}

void printRawPacketBytes(const std::vector<uint8_t>& packet) {
    std::cout << "Raw packet bytes (" << packet.size() << " bytes):\n";
    for (size_t i = 0; i < packet.size(); ++i) {
        std::cout << std::hex << std::uppercase << std::setfill('0')
                  << std::setw(2) << static_cast<int>(packet[i]) << " ";
        if ((i + 1) % 16 == 0) std::cout << '\n';  // 16 bytes/line
    }
    std::cout << std::dec << "\n"; // Reset to decimal
}

std::vector<uint8_t> createMonsterPacket(const std::vector<std::unique_ptr<Monster>>& monsters) {
    std::vector<uint8_t> packet;
    packet.push_back(static_cast<uint8_t>(PacketType::MonsterData));
    packet.push_back(static_cast<uint8_t>(monsters.size()));
    for (const auto& monster : monsters) {

        // Type
        packet.push_back(static_cast<uint8_t>(monster->getType()));

        // Position
        sf::Vector2f pos = monster->getPosition();
        int health = monster->getHealth();
        uint8_t id = monster->getId();
        size_t oldSize = packet.size();
        packet.resize(oldSize + sizeof(float)*2 + sizeof(int) + sizeof(uint8_t));

        std::memcpy(&packet[oldSize], &pos.x, sizeof(float));
        std::memcpy(&packet[oldSize + sizeof(float)], &pos.y, sizeof(float));
        std::memcpy(&packet[oldSize + sizeof(float)*2], &health, sizeof(int));
        std::memcpy(&packet[oldSize + sizeof(float)*2 + sizeof(int)], &id, sizeof(uint8_t));
    }
    return packet;
}


std::vector<std::unique_ptr<Monster>> decodeMonsterPacket(const uint8_t* data, size_t size) {
    std::vector<std::unique_ptr<Monster>> monsters;

    if (data == nullptr) {
        std::cerr << "decodeMonsterPacket: data nullptr\n";
        return monsters;
    }
    if (size < 2) {
        std::cerr << "decodeMonsterPacket: taille du packet trop petite (" << size << ")\n";
        return monsters;
    }
    if (data[0] != static_cast<uint8_t>(PacketType::MonsterData)) {
        std::cerr << "decodeMonsterPacket: type de packet invalide (" << (int)data[0] << ")\n";
        return monsters;
    }

    size_t index = 1;
    uint8_t count = data[index++];
    // std::cout << "decodeMonsterPacket: nombre de monstres = " << (int)count << "\n";

    for (uint8_t i = 0; i < count; ++i) {
        // std::cout << "Décodage du monstre #" << (int)i << ", index = " << index << "\n";

        // Vérification taille avant lecture
        if (index + 1 + sizeof(float)*2 + sizeof(int) > size) {
            std::cerr << "decodeMonsterPacket: données insuffisantes pour le monstre #" << (int)i << "\n";
            break;
        }


        MonsterType type = static_cast<MonsterType>(data[index++]);
        // std::cout << "  Type = " << (int)type << "\n";

        float x, y;
        int health;
        uint8_t id;
        std::memcpy(&x, &data[index], sizeof(float)); 
        index += sizeof(float);
        std::memcpy(&y, &data[index], sizeof(float)); 
        index += sizeof(float);
        std::memcpy(&health, &data[index], sizeof(int)); 
        index += sizeof(int);   
        std::memcpy(&id, &data[index], sizeof(uint8_t));
        index += sizeof(uint8_t);


        // std::cout << "  Position = (" << x << ", " << y << "), Health = " << health << "\n";

        std::unique_ptr<Monster> monster;

        switch(type) {
            case MonsterType::Zombie:
                monster = std::make_unique<Zombie>();
                break;
            default:
                std::cerr << "Type de monstre inconnu: " << static_cast<int>(type) << "\n";
                continue;
        }

        monster->setPosition(x, y);
        monster->setHealth(health);
        monster->setId(id);
        monsters.push_back(std::move(monster));
    }

    return monsters;
}

