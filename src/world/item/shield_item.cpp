#include "world/item/shield_item.h"
#include "world/entity/player.h"
#include "world/inventory/inventory.h"

void ShieldItem::use(ItemInstance* item, Player* player, World*) {
    ItemInstance held = *item;
    held.count = 1;
    if (player->offhand.id == id) {
        player->offhand = ItemInstance();
        return;
    }
    if (player->offhand.isNull()) {
        player->offhand = held;
        player->inventory->consumeSelected();
    }
}
