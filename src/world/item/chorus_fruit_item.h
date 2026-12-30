#ifndef MCPSP_WORLD_ITEM_CHORUS_FRUIT_ITEM_H
#define MCPSP_WORLD_ITEM_CHORUS_FRUIT_ITEM_H

#include "world/item/food_item.h"

class ChorusFruitItem : public FoodItem {
public:
    ChorusFruitItem(short id, int icon) : FoodItem(id, 4, false, icon, .3f) {}
    virtual void useTimeDepleted(ItemInstance* item, Player* player);
};

#endif
