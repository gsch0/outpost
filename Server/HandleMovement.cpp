#include "HandleMovement.hpp"

std::optional<sf::Vector2f> getPlayerPositionById(int id,std::map<ENetPeer*, PlayerInfo>& connectedPlayers) {
    for (auto& [peer, playerInfo] : connectedPlayers) {
        if (playerInfo.id == id) {
            return playerInfo.position;
        }
    }
    return std::nullopt; // Si l'id n'est pas trouvé
}
void handleMovement(ENetPeer* peer, const std::vector<MoveType>& moves, std::map<ENetPeer*, PlayerInfo>& connectedPlayers) {
    auto playerPosition = getPlayerPositionById(connectedPlayers[peer].id, connectedPlayers);
    if (!playerPosition.has_value()) {
        std::cerr << "Player ID " << connectedPlayers[peer].id << " not found.\n";
        return;
    }

    for (const auto& move : moves) {
        switch (move) {
            case MoveType::Up:
                playerPosition->y -= 5.f; // Déplacer vers le haut
                break;
            case MoveType::Down:
                playerPosition->y += 5.f; // Déplacer vers le bas
                break;
            case MoveType::Left:
                playerPosition->x -= 5.f; // Déplacer vers la gauche
                break;
            case MoveType::Right:
                playerPosition->x += 5.f; // Déplacer vers la droite
                break;
            case MoveType::UpRight:
                playerPosition->y -= 5.f;
                playerPosition->x += 5.f; // Déplacer vers le haut
                break;
            case MoveType::DownRight:
                playerPosition->y += 5.f;
                playerPosition->x += 5.f; // Déplacer vers le bas
                break;
            case MoveType::UpLeft:
                playerPosition->y -= 5.f;
                playerPosition->x -= 5.f; // Déplacer vers le haut
                break;
            case MoveType::DownLeft:
                playerPosition->y += 5.f;
                playerPosition->x -= 5.f; // Déplacer vers le bas
                break;
            default:
                std::cerr << "Unknown move type: " << static_cast<int>(move) << "\n";
        }
    }

    // Mettre à jour la position du joueur dans la map
    connectedPlayers[peer].position = *playerPosition;
}