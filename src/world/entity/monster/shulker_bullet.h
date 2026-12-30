
#ifndef MCPSP_WORLD_ENTITY_MONSTER_SHULKER_BULLET_H
#define MCPSP_WORLD_ENTITY_MONSTER_SHULKER_BULLET_H

#include "world/entity/entity.h"

class ShulkerBullet : public Entity {
public:
    ShulkerBullet(Level* level);

    virtual int  getEntityTypeId() const;
    virtual void tick();
    virtual bool isPickable() { return false; }
    virtual bool hurt(const DamageSource&, int) { return false; }
    virtual bool getSpriteItem(short* id, short* data) const;
    virtual float getShadowHeightOffs() { return 0; }
    virtual void addAdditonalSaveData(CompoundTag* tag);
    virtual void readAdditionalSaveData(CompoundTag* tag);

    int ownerId;
    int life;
};

#endif
