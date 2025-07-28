#include "Inventory.hpp"

Item::Item() : id(0), quantity(0), name(""), category(ItemCategory::None) {}

Item::Item(uint8_t id, uint8_t quantity, ItemCategory category)
    : id(id), quantity(quantity), name(getItemNameFromId(id)), category(category) {}

Inventory::Inventory() {
    slots.resize(defaultSize);
}

Inventory::Inventory(size_t size) {
    slots.resize(size);
}

void Inventory::addItem(const Item& item) {
    if (item.id == 0) return;

    Item newItem = item;
    newItem.category = getItemCategoryFromId(item.id); // Assigne la catégorie

    for (auto& slot : slots) {
        if (slot && slot->id == item.id) {
            slot->quantity += item.quantity;
            return;
        }
    }

    for (auto& slot : slots) {
        if (!slot.has_value()) {
            slot = newItem;
            return;
        }
    }

    std::cout << "Inventory full! Could not add item.\n";
}

size_t Inventory::getSize() const {
    return slots.size();
}

const std::optional<Item>& Inventory::getSlot(size_t index) const {
    return slots.at(index);
}

void Inventory::setSlot(size_t index, const Item& item) {
    if (index < slots.size()) {
        slots[index] = item;
    }
}

void Inventory::clearSlot(size_t index) {
    if (index < slots.size()) {
        slots[index] = std::nullopt;
    }
}

void Inventory::printInventory() const {
    std::cout << "Inventory contains " << slots.size() << " slot(s):\n";
    for (size_t i = 0; i < slots.size(); ++i) {
        if (slots[i].has_value()) {
            const Item& item = slots[i].value();
            std::cout << "  [" << i << "] ID: " << static_cast<int>(item.id)
                      << ", Quantity: " << static_cast<int>(item.quantity)
                      << ", Name: " << item.name << '\n';
        } else {
            std::cout << "  [" << i << "] Empty\n";
        }
    }
}

bool Inventory::hasItem(ItemId id, uint8_t quantity) const {
    for (const auto& slot : slots) {
        if (slot && slot->id == static_cast<uint8_t>(id) && slot->quantity >= quantity) {
            return true;
        }
    }
    return false;
}

void Inventory::removeItem(ItemId id, uint8_t quantity) {
    for (auto& slot : slots) {
        if (slot && slot->id == static_cast<uint8_t>(id)) {
            if (slot->quantity >= quantity) {
                slot->quantity -= quantity;
                if (slot->quantity == 0) {
                    slot = std::nullopt;
                }
            }
            break;
        }
    }
}

void Inventory::moveItem(size_t fromIndex, size_t toIndex) {
    if (fromIndex < slots.size() && toIndex < slots.size()) {
        std::swap(slots[fromIndex], slots[toIndex]);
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

const std::vector<Item> Inventory::getItems() const {
    std::vector<Item> result;
    for (const auto& slot : slots) {
        if (slot.has_value()) {
            result.push_back(slot.value());
        }
    }
    return result;
}

std::string getItemNameFromId(uint8_t id) {
    switch (static_cast<TileType>(id)) {
        case TileType::Grass:  return "Herbe";
        case TileType::Water:  return "Eau";
        case TileType::Rock:   return "Pierre";
        case TileType::Tree:   return "Bois";
        case TileType::CraftingTable: return "Table de Craft";
        case TileType::WoodenBarricade: return "Barricade en Bois";
        case TileType::StoneBarricade: return "Barricade en Pierre";
        default: return "Inconnu";
    }
}


ItemCategory getItemCategoryFromId(uint8_t id) {
    switch (id) {
        case 2: return ItemCategory::Resource;       // Exemple : Stone
        case 3: return ItemCategory::Resource;    // Exemple : Wood
        case 4: return ItemCategory::Block;        // Exemple : Crafting Table
        case 5: return ItemCategory::Pickaxe;     // Exemple : Pickaxe
        case 6: return ItemCategory::Axe;         // Exemple : Axe
        case 7: return ItemCategory::Block;      // Exemple : Wooden Barricade
        case 8: return ItemCategory::Block;      // Exemple : Stone Barricade
        case 9: return ItemCategory::Block;      // Exemple : Stone Wall
        default: return ItemCategory::None;
    }
}