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

std::vector<uint8_t> createMapPacket(const std::vector<uint8_t>& mapData) {
    std::vector<uint8_t> packet;
    packet.push_back(static_cast<uint8_t>(PacketType::Map));
    packet.insert(packet.end(), mapData.begin(), mapData.end());
    return packet;
}

std::vector<std::vector<Tile>> decodeMapPacket(const uint8_t* data, size_t size) {
    if (size < 1 + 2) return {}; // 1 octet type + 2 octets taille
    if (data[0] != static_cast<uint8_t>(PacketType::Map)) return {};

    uint8_t width = data[1];
    uint8_t height = data[2];
    if (size < 1 + 2 + width * height) return {};

    std::vector<std::vector<Tile>> map(height, std::vector<Tile>(width));
    size_t idx = 3;
    for (uint8_t y = 0; y < height; ++y) {
        for (uint8_t x = 0; x < width; ++x) {
            map[y][x].type = data[idx++]; // ou adapte selon la structure de Tile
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