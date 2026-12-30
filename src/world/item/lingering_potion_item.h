#ifndef MCPSP_WORLD_ITEM_LINGERING_POTION_ITEM_H
#define MCPSP_WORLD_ITEM_LINGERING_POTION_ITEM_H

#include "world/item/item.h"

class LingeringPotionItem : public Item {
public:
    LingeringPotionItem(short id, int icon) : Item(id) { this->icon = icon; maxStackSize = 1; }
    virtual int getIcon(short) const { return icon; }
    virtual void use(ItemInstance* item, Player* player, World* world);
private:
    int icon;
};

#endif
