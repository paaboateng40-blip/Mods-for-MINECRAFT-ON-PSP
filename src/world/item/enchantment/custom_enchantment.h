#pragma once

#include "world/item/enchantment/enchantment.h"
#include "world/item/item_instance.h"
#include "world/item/item.h"
#include "client/gui/strings.h"

class Player;
class Entity;

namespace CustomEnchant {
    int swiftStrikeLevel(const ItemInstance* item);
    int heavyBladeLevel(const ItemInstance* item);
    int veinMinerLevel(const ItemInstance* item);
    int reinforcedShieldLevel(const ItemInstance* item);
    int soulSpeedLevel(Player* player);
    int netherFortitudeLevel(Entity* entity);
    int enduranceLevel(ItemInstance* piece);
    int attackCooldownTicks(const ItemInstance* item);
    int shieldBlockDurabilityLoss(ItemInstance* shield, int base);
}

class CustomEnchantment : public Enchantment {
public:
    CustomEnchantment(int id, int frequency, const EnchantmentCategory* category, int descId)
        : Enchantment(id, frequency, category) { setDescriptionId(descId); }
    virtual int getMinCost(int level) const { return 10 + 20 * (level - 1); }
    virtual int getMaxCost(int level) const { return getMinCost(level) + 50; }
    virtual int getMaxLevel() const { return 3; }
};

class SwiftStrikeEnchantment : public CustomEnchantment {
public:
    SwiftStrikeEnchantment(int id, int frequency)
        : CustomEnchantment(id, frequency, &EnchantmentCategory::weapon, IDS_ENCHANTMENT_SWIFT_STRIKE) {}
    virtual int getMaxLevel() const { return 3; }
};

class ReinforcedShieldEnchantment : public CustomEnchantment {
public:
    ReinforcedShieldEnchantment(int id, int frequency)
        : CustomEnchantment(id, frequency, &EnchantmentCategory::all, IDS_ENCHANTMENT_REINFORCED_SHIELD) {}
    virtual bool canEnchant(const ItemInstance& item) const { return item.id == ITEM_SHIELD; }
    virtual int getMaxLevel() const { return 2; }
};

class SoulSpeedEnchantment : public CustomEnchantment {
public:
    SoulSpeedEnchantment(int id, int frequency)
        : CustomEnchantment(id, frequency, &EnchantmentCategory::armor_feet, IDS_ENCHANTMENT_SOUL_SPEED) {}
    virtual int getMaxLevel() const { return 3; }
};

class NetherFortitudeEnchantment : public CustomEnchantment {
public:
    NetherFortitudeEnchantment(int id, int frequency)
        : CustomEnchantment(id, frequency, &EnchantmentCategory::armor, IDS_ENCHANTMENT_NETHER_FORTITUDE) {}
    virtual int getMaxLevel() const { return 3; }
};

class VeinMinerEnchantment : public CustomEnchantment {
public:
    VeinMinerEnchantment(int id, int frequency)
        : CustomEnchantment(id, frequency, &EnchantmentCategory::digger, IDS_ENCHANTMENT_VEIN_MINER) {}
    virtual int getMaxLevel() const { return 1; }
};

class HeavyBladeEnchantment : public CustomEnchantment {
public:
    HeavyBladeEnchantment(int id, int frequency)
        : CustomEnchantment(id, frequency, &EnchantmentCategory::weapon, IDS_ENCHANTMENT_HEAVY_BLADE) {}
    virtual int getMaxLevel() const { return 2; }
    virtual int getMinCost(int level) const { return 15 + 15 * (level - 1); }
};

class EnduranceEnchantment : public CustomEnchantment {
public:
    EnduranceEnchantment(int id, int frequency)
        : CustomEnchantment(id, frequency, &EnchantmentCategory::armor, IDS_ENCHANTMENT_ENDURANCE) {}
    virtual int getMaxLevel() const { return 3; }
};
