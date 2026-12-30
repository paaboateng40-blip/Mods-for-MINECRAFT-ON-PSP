#ifndef MCPSP_WORLD_ITEM_SHIELD_ITEM_H
#define MCPSP_WORLD_ITEM_SHIELD_ITEM_H

#include "world/item/item.h"

class ShieldItem : public Item {
public:
    explicit ShieldItem(short id, int icon) : Item(id), icon(icon) {
        maxStackSize = 1;
        maxDamage = 336;
    }
    virtual int  getIcon(short) const { return icon; }
    virtual bool isDamageableItem() const { return true; }
    virtual int  getUseAnimation() const { return 3; }
    virtual int  getMaxUseDuration() const { return 72000; }
    virtual void use(ItemInstance* item, Player* player, World*) override;
private:
    int icon;
};

#endif
