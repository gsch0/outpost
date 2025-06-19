#include "PacketUtils.hpp"
#include <cstring>



PacketType getPacketType(const uint8_t* data, size_t size) {
    if (size < 1) return PacketType::Unknown; // Pas assez de données
    return static_cast<PacketType>(data[0]); // Le premier octet désigne le type
}

std::vector<uint8_t> createIdPacket(uint8_t id) {
    std::vector<uint8_t> packet(sizeof(uint8_t) + sizeof(uint8_t)); // 1 octet pour type + 4 pour id
    packet[0] = static_cast<uint8_t>(PacketType::IdPacket);
    std::memcpy(&packet[1], &id, sizeof(uint8_t)); // copier id à partir du 2e octet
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