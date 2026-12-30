
#ifndef MCPSP_WORLD_ENTITY_MONSTER_SHULKER_H
#define MCPSP_WORLD_ENTITY_MONSTER_SHULKER_H

#include "world/entity/mob.h"

class LocalPlayer;

class Shulker : public Mob {
public:
    Shulker(Level* level);

    virtual int  getEntityTypeId() const;
    virtual int  getCreatureBaseType() const;
    virtual int  getMaxHealth() { return 30; }
    virtual int  getArmorValue();
    virtual void updateAi();
    virtual void travel(float xs, float yf);
    virtual bool canSpawn();
    virtual int  getMaxSpawnClusterSize() { return 1; }
    virtual bool isMonsterClass() { return true; }
    virtual void dropDeathLoot(bool wasKilledByPlayer, int playerBonusLevel);

    virtual const char* getAmbientSound() { return "mob.silverfish.idle"; }
    virtual const char* getHurtSound()    { return "mob.silverfish.hurt"; }
    virtual const char* getDeathSound()   { return "mob.silverfish.death"; }
    virtual float getSoundVolume() { return 0.8f; }

    int peek;       // 0..16 lid openness, used by the renderer
    int attachDir;  // -1 = detached, otherwise index into kFaceNeighbor of the solid block it clings to

private:
    LocalPlayer* target;
    int  retargetTime;
    int  shootCooldown;
    int  attachTimer;
};

#endif
