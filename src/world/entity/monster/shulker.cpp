
#include "world/entity/monster/shulker.h"
#include "world/entity/monster/shulker_bullet.h"
#include "world/entity/entity_types.h"
#include "world/entity/entity_renderer_id.h"
#include "world/entity/local_player.h"
#include "world/level/level.h"
#include "world/level/chunk/chunk.h"
#include "world/item/item.h"
#include "world/difficulty.h"
#include "util/mth.h"
#include <cmath>

Shulker::Shulker(Level* level) : Mob(level) {
    xpReward = 5;
    target = 0;
    retargetTime = 0;
    shootCooldown = 60 + sharedRandom.nextInt(60);
    attachTimer = 0;
    attachDir = -1;
    peek = 0;

    health = getMaxHealth();
    entityRendererId = ER_SHULKER_RENDERER;
    setSize(1, 1);
    heightOffset = 0.0f;
}

int Shulker::getEntityTypeId() const { return EntityTypes::IdShulker; }
int Shulker::getCreatureBaseType() const { return EntityTypes::BaseEnemy; }
int Shulker::getArmorValue() { return 20; }

static bool shulkerNeighborSolid(Level* level, int x, int y, int z, int dir) {
    return level->isSolidTile(x + kFaceNeighbor[dir][0],
                              y + kFaceNeighbor[dir][1],
                              z + kFaceNeighbor[dir][2]);
}

void Shulker::updateAi() {
    if (!level->isClientSide && level->getDifficulty() == Difficulty::PEACEFUL) { remove(); return; }
    checkDespawn();
    if (removed) return;

    if (target && (target != level->player || !target->isAlive())) target = 0;
    if (!target || retargetTime-- <= 0) {
        target = level->getNearestAttackablePlayer(this, 16);
        retargetTime = 40 + sharedRandom.nextInt(80);
    }

    const int bx = (int)floorf(x), by = (int)floorf(y), bz = (int)floorf(z);
    if (++attachTimer >= 10) {
        attachTimer = 0;
        if (attachDir < 0 || attachDir > 5 || !shulkerNeighborSolid(level, bx, by, bz, attachDir)) {
            attachDir = -1;
            for (int d = 0; d < 6; d++)
                if (shulkerNeighborSolid(level, bx, by, bz, d)) { attachDir = d; break; }
        }
    }

    if (target) {
        const float dx = target->x - x, dz = target->z - z;
        yRot = yBodyRot = -atan2f(dx, dz) * 180.0f / Mth::PI;

        const float dist = target->distanceTo(this);
        const int wantPeek = (dist < 14.0f && canSee(target)) ? 16 : 0;
        if (peek < wantPeek) peek++;
        else if (peek > wantPeek) peek--;

        if (shootCooldown > 0) shootCooldown--;
        if (peek >= 12 && shootCooldown <= 0 && canSee(target) && dist < 16.0f) {
            ShulkerBullet* bullet = new ShulkerBullet(level);
            bullet->moveTo(x, y + 0.6f, z, yRot, 0);
            const float ty = target->y + target->bbHeight * 0.5f;
            float dx = target->x - bullet->x;
            float dy = ty - bullet->y;
            float dz = target->z - bullet->z;
            float d = sqrtf(dx * dx + dy * dy + dz * dz);
            if (d > 0.001f) {
                const float s = 0.45f / d;
                bullet->xd = dx * s + xd * 0.3f;
                bullet->yd = dy * s;
                bullet->zd = dz * s + zd * 0.3f;
            }
            bullet->ownerId = entityId;
            level->addEntity(bullet);
            shootCooldown = 70 + sharedRandom.nextInt(60);
            level->playSound(this, "mob.silverfish.hurt", 0.6f, 1.6f);
        }
    } else {
        if (peek > 0) peek--;
        if (attachDir >= 0 && attachDir <= 5) {
            const float nx = (float)kFaceNeighbor[attachDir][0];
            const float nz = (float)kFaceNeighbor[attachDir][2];
            if (nx != 0.0f || nz != 0.0f)
                yRot = yBodyRot = -atan2f(nx, nz) * 180.0f / Mth::PI;
        }
    }

    if (attachDir >= 0) { xd = 0.0f; yd = 0.0f; zd = 0.0f; }
}

void Shulker::travel(float xs, float yf) {
    if (attachDir >= 0) return;
    Mob::travel(xs, yf);
}

bool Shulker::canSpawn() {
    return level->getDifficulty() > Difficulty::PEACEFUL;
}

void Shulker::dropDeathLoot(bool wasKilledByPlayer, int) {
    if (wasKilledByPlayer)
        spawnAtLocation(ITEM_SHULKER_SHELL, 1 + sharedRandom.nextInt(2));
}
