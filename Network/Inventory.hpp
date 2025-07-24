#pragma once

#include <vector>
#include <cstdint>
#include <iostream>
#include <string>
#include <optional>
#include "MapData.hpp"
#include "Crafting.hpp"
#include "ItemId.hpp"
#include <algorithm>


std::string getItemNameFromId(uint8_t id);



enum class ItemCategory {
    None,
    Resource =1,
    Block = 2,
    Tool = 3,
    Axe = 4,
    Pickaxe = 5,
    Consumable
};
ItemCategory getItemCategoryFromId(uint8_t id);

struct Item {
    uint8_t id = 0;
    uint8_t quantity = 0;
    std::string name;
    ItemCategory category = ItemCategory::None;
    Item();
    Item(uint8_t id, uint8_t quantity, ItemCategory category = ItemCategory::None);
};


class Inventory {
private:
    std::vector<std::optional<Item>> slots;
    static constexpr size_t defaultSize = 24;

public:
    Inventory();
    Inventory(size_t size);

    void addItem(const Item& item);
    size_t getSize() const;
    const std::optional<Item>& getSlot(size_t index) const;
    void setSlot(size_t index, const Item& item);
    void clearSlot(size_t index);

    void printInventory() const;
    const std::vector<Item> getItems() const;
    bool craftItem(ItemId id);
    bool canCraft(ItemId itemId) const;
    void removeIngredientsForCraft(ItemId itemId);
    bool hasItem(ItemId id, uint8_t quantity) const;
    void removeItem(ItemId id, uint8_t quantity);
    void moveItem(size_t fromIndex, size_t toIndex);
};
