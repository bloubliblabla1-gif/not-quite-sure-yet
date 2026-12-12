#include "enhancement.h"

Enhancement::Enhancement(int itemAmount) {
    amount = itemAmount;
}

void Enhancement::onApply(std::unique_ptr<Item> appliedItemArg) {
    appliedItem = std::move(appliedItemArg);
}
void Enhancement::onRemove() {
    //removes itself from the item then kills itself
}

int Enhancement::damage_calculator(int percentDamageIncrease, int flatDamageIncrease, bool flatDamageIncreaseBeforeBool, bool exponentialPercentagesSelfBool, int currentDamage, int repetitions) {
    int calculatedDamage = currentDamage;
    int calculateFlatDamage = 0;
    calculateFlatDamage += flatDamageIncrease * repetitions;
    if (flatDamageIncreaseBeforeBool) {
        calculatedDamage += calculateFlatDamage;
    }

    if (exponentialPercentagesSelfBool) {
        calculatedDamage = calculatedDamage * ((1 + percentDamageIncrease) ^ repetitions);
    }
    else {
        calculatedDamage = calculatedDamage + (percentDamageIncrease * repetitions);
    }

    if (!flatDamageIncreaseBeforeBool) {
        calculatedDamage += calculateFlatDamage;
    }
    return calculatedDamage;
}