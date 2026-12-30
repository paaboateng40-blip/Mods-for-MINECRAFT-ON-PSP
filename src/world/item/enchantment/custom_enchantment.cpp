#include "world/item/enchantment/custom_enchantment.h"
#include "world/item/enchantment/enchantment_helper.h"
#include "world/item/item_instance.h"
#include "world/entity/player.h"
#include "world/entity/entity.h"
#include "world/item/armor_item.h"
#include "client/gui/strings.h"

namespace CustomEnchant {

    int swiftStrikeLevel(const ItemInstance* item) {
        return item ? EnchantmentHelper::getEnchantmentLevel(22, item) : 0;
    }
    int heavyBladeLevel(const ItemInstance* item) {
        return item ? EnchantmentHelper::getEnchantmentLevel(27, item) : 0;
    }
    int veinMinerLevel(const ItemInstance* item) {
        return item ? EnchantmentHelper::getEnchantmentLevel(26, item) : 0;
    }
    int reinforcedShieldLevel(const ItemInstance* item) {
        return item ? EnchantmentHelper::getEnchantmentLevel(23, item) : 0;
    }
    int soulSpeedLevel(Player* player) {
        if (!player) return 0;
        int lvl = 0;
        ItemInstance* boots = player->getArmor(ArmorItem::SLOT_FEET);
        if (boots) lvl = EnchantmentHelper::getEnchantmentLevel(24, boots);
        return lvl;
    }
    int netherFortitudeLevel(Entity* entity) {
        return entity ? EnchantmentHelper::getEquipmentLevel(25, entity) : 0;
    }
    int enduranceLevel(ItemInstance* piece) {
        return piece ? EnchantmentHelper::getEnchantmentLevel(28, piece) : 0;
    }

    int attackCooldownTicks(const ItemInstance* item) {
        int cd = 10;
        cd -= 2 * swiftStrikeLevel(item);
        cd += 4 * heavyBladeLevel(item);
        return cd < 4 ? 4 : cd;
    }

    int shieldBlockDurabilityLoss(ItemInstance* shield, int base) {
        int lvl = reinforcedShieldLevel(shield);
        if (lvl > 0 && (Entity::sharedRandom.nextInt(100) < 40 * lvl)) return 0;
        return base;
    }

}
