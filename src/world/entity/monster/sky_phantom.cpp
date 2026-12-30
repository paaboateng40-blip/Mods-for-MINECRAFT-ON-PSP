
#include "world/entity/monster/sky_phantom.h"
#include "world/entity/entity_types.h"
#include "world/entity/entity_renderer_id.h"
#include "world/entity/local_player.h"
#include "world/level/level.h"
#include "world/difficulty.h"
#include "util/mth.h"
#include <cmath>

SkyPhantom::SkyPhantom(Level* level) : FlyingMob(level) {
    xpReward = 5;
    target = 0;
    retargetTime = 0;
    swoopCooldown = 0;
    swoopTime = 0;
    oSwoopTime = 0;
    attackCooldown = 0;
    orbitAngle = sharedRandom.nextFloat() * 360.0f;
    orbitDir = sharedRandom.nextInt(2) == 0 ? -1 : 1;
    orbitRadius = 14.0f + sharedRandom.nextFloat() * 8.0f;

    health = getMaxHealth();
    entityRendererId = ER_PHANTOM_RENDERER;
    setSize(3, 3);
    heightOffset = 0.0f;
}

int SkyPhantom::getEntityTypeId() const { return EntityTypes::IdSkyPhantom; }
int SkyPhantom::getCreatureBaseType() const { return EntityTypes::BaseEnemy; }

void SkyPhantom::updateAi() {
    if (!level->isClientSide && level->getDifficulty() == Difficulty::PEACEFUL) { remove(); return; }
    checkDespawn();
    if (removed) return;

    oSwoopTime = swoopTime;
    if (swoopTime > 0) swoopTime--;
    if (swoopCooldown > 0) swoopCooldown--;
    if (attackCooldown > 0) attackCooldown--;

    if (target && (target != level->player || !target->isAlive())) target = 0;
    if (!target || retargetTime-- <= 0) {
        target = level->getNearestAttackablePlayer(this, 64);
        retargetTime = 60 + sharedRandom.nextInt(120);
    }

    float wx, wy, wz;
    float accel = 0.025f;

    if (target) {
        Entity* t = (Entity*)target;
        const float px = t->x;
        const float py = t->y + t->bbHeight * 0.5f;
        const float pz = t->z;

        if (swoopTime > 0) {
            wx = px; wy = py - 0.5f; wz = pz;
            accel = 0.06f;

            const float ddx = px - x, ddy = (py - 0.5f) - y, ddz = pz - z;
            const float dd = sqrtf(ddx * ddx + ddy * ddy + ddz * ddz);
            if (dd < 1.6f && attackCooldown <= 0 && t->isAlive()) {
                attackCooldown = 25;
                t->hurt(DamageSource::mobAttack(this), 3);
                level->playSound(this, "mob.bat.hurt", 0.6f, 1.4f);
            }
        } else {
            if (swoopCooldown <= 0 && canSee(t) && sharedRandom.nextInt(70) == 0) {
                swoopTime = 40;
                swoopCooldown = 220 + sharedRandom.nextInt(260);
                level->playSound(this, "mob.bat.takeoff", 0.5f, 1.3f + sharedRandom.nextFloat() * 0.4f);
            }
            orbitAngle += orbitDir * 0.085f;
            if (sharedRandom.nextInt(200) == 0) {
                orbitDir = -orbitDir;
                orbitRadius = 12.0f + sharedRandom.nextFloat() * 10.0f;
            }
            wx = px + cosf(orbitAngle * Mth::PI / 180.0f) * orbitRadius;
            wz = pz + sinf(orbitAngle * Mth::PI / 180.0f) * orbitRadius;
            wy = py + 8.0f + 3.0f * sinf(orbitAngle * 0.5f * Mth::PI / 180.0f);
        }
    } else {
        orbitAngle += orbitDir * 0.05f;
        wx = x + cosf(orbitAngle * Mth::PI / 180.0f) * 20.0f;
        wz = z + sinf(orbitAngle * Mth::PI / 180.0f) * 20.0f;
        wy = y + 6.0f + 2.0f * sinf(tickCount * 0.05f);
    }

    float dx = wx - x, dy = wy - y, dz = wz - z;
    const float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    if (dist > 0.001f) {
        const float s = accel / dist;
        xd += dx * s; yd += dy * s; zd += dz * s;
    }

    const float spd = sqrtf(xd * xd + yd * yd + zd * zd);
    const float maxSpd = swoopTime > 0 ? 0.42f : 0.30f;
    if (spd > maxSpd) {
        const float k = maxSpd / spd;
        xd *= k; yd *= k; zd *= k;
    }

    if (spd > 0.01f)
        yBodyRot = yRot = -atan2f(xd, zd) * 180 / Mth::PI;
    else
        xRot = 0;
}

bool SkyPhantom::canSpawn() {
    return level->getDifficulty() > Difficulty::PEACEFUL && !level->isDay() && FlyingMob::canSpawn();
}
