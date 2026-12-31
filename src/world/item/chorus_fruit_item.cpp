#include "world/item/chorus_fruit_item.h"
#include "world/entity/player.h"
#include "world/level/level.h"
#include "world/level/chunk/chunk.h"
#include "util/mth.h"
#include <cmath>

void ChorusFruitItem::useTimeDepleted(ItemInstance* item, Player* player) {
    FoodItem::useTimeDepleted(item, player);
    float bx = player->x, by = player->y, bz = player->z;
    bool found = false;
    for (int attempt = 0; attempt < 16; attempt++) {
        const float tx = player->x + (Entity::sharedRandom.nextFloat() - 0.5f) * 16.0f;
        const float tz = player->z + (Entity::sharedRandom.nextFloat() - 0.5f) * 16.0f;
        const float ty = player->y + (Entity::sharedRandom.nextInt(16) - 8);
        const int xt = Mth::floor(tx), yt = Mth::floor(ty), zt = Mth::floor(tz);
        if (!player->level->hasChunksAt(xt, yt, zt, xt, yt, zt)) continue;
        if (player->level->getTile(xt, yt, zt) != 0) continue;
        if (player->level->getTile(xt, yt + 1, zt) != 0) continue;
        if (materialOf((unsigned char)player->level->getTile(xt, yt - 1, zt)).blocksMotion()) {
            bx = tx; by = ty; bz = tz; found = true; break;
        }
    }
    if (!found) {
        bx = player->x + (Entity::sharedRandom.nextFloat() - 0.5f) * 16.0f;
        bz = player->z + (Entity::sharedRandom.nextFloat() - 0.5f) * 16.0f;
        by = player->y + (Entity::sharedRandom.nextInt(16) - 8);
    }
    player->setPos(bx, by, bz);
    player->xo = player->xOld = player->x;
    player->yo = player->yOld = player->y;
    player->zo = player->zOld = player->z;
    player->xd = player->yd = player->zd = 0.0f;
    player->fallDistance = 0;
}
