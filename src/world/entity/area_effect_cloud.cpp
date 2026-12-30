#include "world/entity/area_effect_cloud.h"
#include "world/item/item.h"
#include "world/entity/entity_types.h"
#include "world/entity/local_player.h"
#include "world/entity/player.h"
#include "world/level/level.h"
#include "world/damagesource/damage_source.h"
#include "client/renderer/particle.h"
#include <cmath>

AreaEffectCloud::AreaEffectCloud(Level* level) : Entity(level) {
    dragonBreath = false; life = 100; pulseTimer = 0;
    effectId = MobEffect::REGENERATION; effectAmplifier = 0;
}

AreaEffectCloud::AreaEffectCloud(Level* level, float x, float y, float z, bool db)
    : Entity(level) {
    this->x = x; this->y = y; this->z = z;
    dragonBreath = db; life = db ? 160 : 100; pulseTimer = 0;
    effectId = MobEffect::REGENERATION; effectAmplifier = 0;
}

int AreaEffectCloud::getEntityTypeId() const { return EntityTypes::IdAreaEffectCloud; }

void AreaEffectCloud::addAdditonalSaveData(CompoundTag* tag) {
    tag->putByte("dragonBreath", dragonBreath ? 1 : 0);
    tag->putInt("life", life);
}

void AreaEffectCloud::readAdditionalSaveData(CompoundTag* tag) {
    dragonBreath = tag->getByte("dragonBreath") != 0;
    life = tag->getInt("life");
}

bool AreaEffectCloud::getSpriteItem(short* id, short* data) const {
    *id = ITEM_DRAGONS_BREATH; *data = 0; return true;
}

void AreaEffectCloud::tick() {
    Entity::tick();
    if (--life <= 0) { remove(); return; }
    if (level->w->time % 4 == 0)
        particlesBubble(x + (Entity::sharedRandom.nextFloat() - 0.5f) * 2.0f,
                        y + Entity::sharedRandom.nextFloat() * 1.5f,
                        z + (Entity::sharedRandom.nextFloat() - 0.5f) * 2.0f, 0, 0.02f, 0);
    if (--pulseTimer > 0) return;
    pulseTimer = 20;
    Player* p = level->player;
    if (!p) return;
    const float dx = p->x - x, dy = (p->y + 1.4f) - y, dz = p->z - z;
    if (dx * dx + dy * dy + dz * dz > 3.5f * 3.5f) return;
    if (dragonBreath) {
        p->hurt(DamageSource::dragonbreath, 1);
        p->addEffect(MobEffectInstance(MobEffect::WITHER, 40, 0));
    } else {
        p->addEffect(MobEffectInstance(effectId, 40, effectAmplifier));
        p->addEffect(MobEffectInstance(MobEffect::FIRE_RESISTANCE, 40, 0));
    }
}
