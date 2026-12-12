#include "../../base/enhancement.h"
#include "turretBarrelUpgradeUnit.h"

BarrelUpgradeUnit::BarrelUpgradeUnit(int itemAmount)
    : Enhancement(itemAmount) {}

void BarrelUpgradeUnit::onApply(std::unique_ptr<Item> appliedItemArg) {
    int currentDamage = appliedItemArg->currentDamage;
    //this name WILL mess something up in the future
    appliedItemArg->currentDamage = damage_calculator(percentDamageIncrease,flatDamageIncrease, flatDamageIncreaseBeforeBool, exponentialSelfBool,currentDamage, amount);
    Enhancement::onApply(std::move(appliedItemArg));
    }