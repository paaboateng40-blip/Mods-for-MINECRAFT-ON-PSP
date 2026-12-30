
#ifndef MCPSP_WORLD_ENTITY_MONSTER_SKY_PHANTOM_H
#define MCPSP_WORLD_ENTITY_MONSTER_SKY_PHANTOM_H

#include "world/entity/flying_mob.h"

class LocalPlayer;

class SkyPhantom : public FlyingMob {
public:
    SkyPhantom(Level* level);

    virtual int  getEntityTypeId() const;
    virtual int  getCreatureBaseType() const;
    virtual int  getMaxHealth() { return 20; }
    virtual void updateAi();
    virtual bool canSpawn();
    virtual int  getMaxSpawnClusterSize() { return 1; }
    virtual bool isMonsterClass() { return true; }

    virtual const char* getAmbientSound() { return "mob.bat.idle"; }
    virtual const char* getHurtSound()    { return "mob.bat.hurt"; }
    virtual const char* getDeathSound()   { return "mob.bat.death"; }
    virtual float getSoundVolume() { return 0.6f; }

    bool isSwooping() const { return swoopTime > 0; }

    int swoopTime;
    int oSwoopTime;
    int attackCooldown;

private:
    LocalPlayer* target;
    int  retargetTime;
    int  swoopCooldown;
    float orbitAngle;
    float orbitRadius;
    int  orbitDir;
};

#endif
