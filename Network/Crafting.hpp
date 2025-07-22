#include <vector>
#include "ItemId.hpp"
struct CraftRecipe {
    std::vector<std::pair<ItemId, int>> ingredients;  // {id, quantité}
    ItemId result;
    int resultQuantity;
};


inline  const std::vector<CraftRecipe> allRecipes = {
    {{{ItemId::Wood, 4}},ItemId::CraftingTable, 1},
    
};
