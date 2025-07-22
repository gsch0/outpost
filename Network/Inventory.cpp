#include "Inventory.hpp"

Item::Item() : id(0), quantity(0) {}
Item::Item(uint8_t id, uint8_t quantity) : id(id), quantity(quantity) {}

void Inventory::addItem(const Item& item) {
    for (auto& it : items) {
        if (it.id == item.id) {
            it.quantity += item.quantity;
            return;
        }
    }
    // Si l'item n'existe pas, on l'ajoute normalement
    items.push_back(item);
}
size_t Inventory::getSize() const {
    return items.size();
}

const std::vector<Item>& Inventory::getItems() const {
    return items;
}

const Item& Inventory::getItem(size_t index) const {
    return items.at(index);
}


void Inventory::printInventory() const {
    if (items.empty()) {
        std::cout << "Inventory is empty.\n";
        return;
    }

    std::cout << "Inventory contains " << items.size() << " item(s):\n";
    for (size_t i = 0; i < items.size(); ++i) {
        const Item& item = items[i];
        std::cout << "  [" << i << "] "
          << "ID: " << static_cast<int>(item.id)
          << ", Quantity: " << static_cast<int>(item.quantity) <<  '\n';
    }
}

std::string getItemNameFromId(uint8_t id) {
    switch (static_cast<TileType>(id)) {
        case TileType::Grass:  return "Herbe";
        case TileType::Water:  return "Eau";
        case TileType::Rock:   return "Pierre";
        case TileType::Tree:   return "Bois";
        case TileType::Desert: return "Sable";
        case TileType::Road:   return "Route";
        default: return "Inconnu";
    }
}

