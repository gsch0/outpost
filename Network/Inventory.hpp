#pragma once
#include <vector>
#include <cstdint>
#include <iostream>
#include <string>
#include "MapData.hpp"
#include "Crafting.hpp"
#include "ItemId.hpp"
#include <algorithm>

std::string getItemNameFromId(uint8_t id);
struct Item {
    uint8_t id = 0;
    uint8_t quantity = 0;
    std::string name;

    Item();
    Item(uint8_t id, uint8_t quantity);
};

class Inventory {
private:
    std::vector<Item> items;
    

public:
    void addItem(const Item& item);
    size_t getSize() const;
    const std::vector<Item>& getItems() const;
    const Item& getItem(size_t index) const;
    void printInventory() const;
    bool craftItem(ItemId id);
    bool canCraft(ItemId itemId) const;
    void removeIngredientsForCraft(ItemId itemId);
    bool hasItem(ItemId id, uint8_t quantity) const;
    void removeItem(ItemId id, uint8_t quantity);
};

