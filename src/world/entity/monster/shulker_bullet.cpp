
#include "world/entity/monster/shulker_bullet.h"
#include "world/entity/entity_types.h"
#include "world/entity/entity_renderer_id.h"
#include "world/entity/local_player.h"
#include "world/entity/mob.h"
#include "world/item/item.h"
#include "world/effect/mob_effect.h"
#include "world/level/level.h"
#include "world/level/world.h"
#include "world/level/chunk/chunk.h"
#include "client/player/player_state.h"
#include "nbt/compound_tag.h"
#include "util/mth.h"
#include <cmath>

static const float RAD = 180.0f / Mth::PI;

ShulkerBullet::ShulkerBullet(Level* level) : Entity(level) {
    ownerId = -1;
    life = 0;
    setSize(0.2f, 0.2f);
    entityRendererId = ER_SHULKER_BULLET_RENDERER;
}

int ShulkerBullet::getEntityTypeId() const { return EntityTypes::IdShulkerBullet; }

bool ShulkerBullet::getSpriteItem(short* id, short* data) const {
    *id = ITEM_SHULKER_BULLET; *data = 0; return true;
}

void ShulkerBullet::addAdditonalSaveData(CompoundTag* tag) {
    tag->putInt("Owner", ownerId);
}

void ShulkerBullet::readAdditionalSaveData(CompoundTag* tag) {
    ownerId = tag->getInt("Owner");
}

void ShulkerBullet::tick() {
    xOld = x; yOld = y; zOld = z;
    baseTick();

    if (level->player && level->player->isAlive()) {
        LocalPlayer* p = level->player;
        const float dx = p->x - x, dy = (p->y + p->bbHeight * 0.5f) - y, dz = p->z - z;
        const float d = sqrtf(dx * dx + dy * dy + dz * dz);
        if (d > 0.001f && d < 32.0f) {
            const float s = 0.05f / d;
            xd += dx * s; yd += dy * s; zd += dz * s;
        }
    }
    const float sp = sqrtf(xd * xd + yd * yd + zd * zd);
    if (sp > 0.55f) { const float k = 0.55f / sp; xd *= k; yd *= k; zd *= k; }

    float nx = x + xd, ny = y + yd, nz = z + zd;
    BlockHit tileHit = worldClip(level->w, x, y, z, nx, ny, nz, false, true);
    if (tileHit.hit) {
        nx = tileHit.x + tileHit.clickX;
        ny = tileHit.y + tileHit.clickY;
        nz = tileHit.z + tileHit.clickZ;
    }

    float sxd = nx - x, syd = ny - y, szd = nz - z;
    const float dist = Mth::sqrt(sxd * sxd + syd * syd + szd * szd);
    if (dist > 1e-6f) {
        const float ux = sxd / dist, uy = syd / dist, uz = szd / dist;
        float t = dist;
        bool hitPlayer = false;
        if (level->player && level->player->isAlive()) {
            LocalPlayer* p = level->player;
            const float pf = p->y - PLAYER_EYE;
            AABB pbb(p->x - PLAYER_W * 0.5f, pf, p->z - PLAYER_W * 0.5f,
                     p->x + PLAYER_W * 0.5f, pf + PLAYER_H, p->z + PLAYER_W * 0.5f);
            if (pbb.grow(0.3f, 0.3f, 0.3f).clip(x, y, z, ux, uy, uz, dist, t)) hitPlayer = true;
        }
        if (hitPlayer) {
            level->player->addEffect(MobEffectInstance(MobEffect::LEVITATION, 100, 0));
            remove();
            return;
        }
        if (tileHit.hit) { remove(); return; }
    }

    x += xd; y += yd; z += zd;
    const float sd = Mth::sqrt(xd * xd + zd * zd);
    yRot = atan2f(xd, zd) * RAD;
    xRot = atan2f(yd, sd) * RAD;
    setPos(x, y, z);

    if (++life >= 200) remove();
}
