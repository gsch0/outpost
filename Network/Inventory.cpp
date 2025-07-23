#include "Inventory.hpp"

Item::Item() : id(0), quantity(0), name("") {}

Item::Item(uint8_t id, uint8_t quantity)
    : id(id), quantity(quantity) {}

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
bool Inventory::hasItem(ItemId id, uint8_t quantity) const {
    for (const auto& item : items) {
        if (item.id == static_cast<uint8_t>(id) && item.quantity >= quantity) {
            return true;
        }
    }
    return false;
}

void Inventory::removeItem(ItemId id, uint8_t quantity) {
    for (auto& item : items) {
        if (item.id == static_cast<uint8_t>(id)) {
            if (item.quantity >= quantity) {
                item.quantity -= quantity;
                if (item.quantity == 0) {
                    // Supprime les items à quantité 0
                    items.erase(std::remove_if(items.begin(), items.end(), [&](const Item& i) {
                        return i.id == static_cast<uint8_t>(id) && i.quantity == 0;
                    }), items.end());
                }
            }
            break;
        }
    }
}


bool Inventory::canCraft(ItemId itemId) const {
    for (const auto& recipe : allRecipes) {
        if (recipe.result == itemId) {
            for (const auto& ingredient : recipe.ingredients) {
                if (!hasItem(ingredient.first, ingredient.second)) {
                    return false;
                }
            }
            return true;
        }
    }
    return false;
}

void Inventory::removeIngredientsForCraft(ItemId itemId) {
    for (const auto& recipe : allRecipes) {
        if (recipe.result == itemId) {
            for (const auto& ingredient : recipe.ingredients) {
                removeItem(ingredient.first, ingredient.second);
            }
            return;
        }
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

