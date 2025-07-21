#include "Inventory.hpp"

Item::Item() : id(0), quantity(0) {}
Item::Item(uint8_t id, uint8_t quantity) : id(id), quantity(quantity) {}

void Inventory::addItem(const Item& item) {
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
