#include <vector>
#include "ItemId.hpp"
struct CraftRecipe {
    std::vector<std::pair<ItemId, int>> ingredients;  // {id, quantité}
    ItemId result;
    int resultQuantity;
};


inline  const std::vector<CraftRecipe> allRecipes = {
    {{{ItemId::Wood, 4}},ItemId::CraftingTable, 1},
    {{{ItemId::Wood, 5}},ItemId::WoodenPickaxe, 1},
    {{{ItemId::Wood, 5}},ItemId::WoodenAxe, 1},
    {{{ItemId::Wood, 5}},ItemId::WoodenSword, 1},
    {{{ItemId::Wood, 4}},ItemId::WoodenBarricade, 1},
    {{{ItemId::Stone, 4}},ItemId::StoneBarricade, 1},
};
