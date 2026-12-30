#include "world/item/fireworks_item.h"
#include "world/item/armor_item.h"
#include "client/gamemode/gamemode.h"
#include "world/entity/firework_rocket.h"
#include "world/entity/area_effect_cloud.h"
#include "world/entity/player.h"
#include "world/level/level.h"
#include "world/level/tile/tile_gui_hooks.h"
#include "client/renderer/particle.h"

bool FireworksItem::useOn(ItemInstance* item, Player*, World*, int x, int y, int z, int,
                          float clickX, float clickY, float clickZ) {
    if (!Entity::hasFreeSlot()) return false;
    g_level.addEntity(new FireworkRocket(&g_level, x + clickX, y + clickY, z + clickZ, *item));
    if (!(g_gameMode && g_gameMode->isCreative()) && --item->count <= 0) item->setNull();
    return true;
}

void FireworksItem::use(ItemInstance* item, Player* player, World* world) {
    if (player && player->isGliding()) {
        player->glideBoostTimer = 60;
        player->armor[ArmorItem::SLOT_TORSO].hurt(4, player);
        if (player->armor[ArmorItem::SLOT_TORSO].count <= 0) player->armor[ArmorItem::SLOT_TORSO].setNull();
        particlesCrit(player->x, player->y + 1.0f, player->z, 0, 0.05f, 0);
        if (!(g_gameMode && g_gameMode->isCreative()) && --item->count <= 0) item->setNull();
        return;
    }
}

void WrittenBookItem::use(ItemInstance*, Player*, World*) { guiOpenBook(); }
