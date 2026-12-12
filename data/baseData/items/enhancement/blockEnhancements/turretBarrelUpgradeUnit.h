#pragma once
#include "../../base/enhancement.h"
class BarrelUpgradeUnit : public Enhancement {
    public:
    explicit BarrelUpgradeUnit(int itemAmount);
    virtual void onFire(std::unique_ptr<Item>) {}
    static constexpr std::string_view TEXTURE_PATH = "../../../../textures/barrelUpgradeUnit.png";
    virtual void onApply(std::unique_ptr<Item> appliedItemArg) override;


    protected:
    inline static std::vector<std::string> tags = {"barrel"};
    inline static std::string name = "base item";


    inline static int percentDamageIncrease = 20;
    inline static int flatDamageIncrease = 5;
    inline static int enhancementSlotStackLimit = 1;
    inline static bool flatDamageIncreaseBeforeBool = 0;
    inline static bool exponentialSelfBool = 0;
    





};