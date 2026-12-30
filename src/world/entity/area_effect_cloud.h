#ifndef MCPSP_WORLD_ENTITY_AREA_EFFECT_CLOUD_H
#define MCPSP_WORLD_ENTITY_AREA_EFFECT_CLOUD_H

#include "world/entity/entity.h"
#include "world/effect/mob_effect.h"
#include "nbt/compound_tag.h"

class AreaEffectCloud : public Entity {
public:
    explicit AreaEffectCloud(Level* level);
    AreaEffectCloud(Level* level, float x, float y, float z, bool dragonBreath);

    virtual void tick();
    virtual int  getEntityTypeId() const;
    virtual bool isAttackable() { return false; }
    virtual bool getSpriteItem(short* id, short* data) const;
    virtual void addAdditonalSaveData(CompoundTag* tag);
    virtual void readAdditionalSaveData(CompoundTag* tag);

    bool dragonBreath;
    int  life;
    int  pulseTimer;
    int  effectId;
    int  effectAmplifier;
};

#endif
