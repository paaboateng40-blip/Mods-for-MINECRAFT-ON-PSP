#include "world/item/lingering_potion_item.h"
#include "world/item/armor_item.h"
#include "world/entity/area_effect_cloud.h"
#include "world/entity/player.h"
#include "world/level/level.h"
#include "client/gamemode/gamemode.h"

void LingeringPotionItem::use(ItemInstance* item, Player* player, World* world) {
    (void)world;
    if (!Entity::hasFreeSlot() || !player->level) return;
    AreaEffectCloud* cloud = new AreaEffectCloud(player->level, player->x, player->y + 1.5f, player->z, false);
    player->level->addEntity(cloud);
    if (!(g_gameMode && g_gameMode->isCreative()) && --item->count <= 0) item->setNull();
}
