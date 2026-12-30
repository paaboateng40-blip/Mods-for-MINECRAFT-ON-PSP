#include "world/item/chorus_fruit_item.h"
#include "world/entity/player.h"
#include "world/level/level.h"
#include "world/level/chunk/chunk.h"
#include "util/mth.h"
#include <cmath>

void ChorusFruitItem::useTimeDepleted(ItemInstance* item, Player* player) {
    FoodItem::useTimeDepleted(item, player);
    for (int attempt = 0; attempt < 16; attempt++) {
        const float tx = player->x + (Entity::sharedRandom.nextFloat() - 0.5f) * 16.0f;
        const float tz = player->z + (Entity::sharedRandom.nextFloat() - 0.5f) * 16.0f;
        const float ty = player->y + (Entity::sharedRandom.nextInt(16) - 8);
        const int xt = Mth::floor(tx), yt = Mth::floor(ty), zt = Mth::floor(tz);
        if (!player->level->hasChunksAt(xt, yt, zt, xt, yt, zt)) continue;
        if (player->level->getTile(xt, yt, zt) != 0) continue;
        if (player->level->getTile(xt, yt + 1, zt) != 0) continue;
        if (materialOf((unsigned char)player->level->getTile(xt, yt - 1, zt)).blocksMotion()) {
            player->x = tx; player->y = ty; player->z = tz;
            player->xd = player->yd = player->zd = 0.0f;
            return;
        }
    }
}
