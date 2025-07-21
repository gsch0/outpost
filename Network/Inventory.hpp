#pragma once
#include <vector>
#include <cstdint>

struct Item {
    uint8_t id = 0;
    uint8_t quantity = 0;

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
};
