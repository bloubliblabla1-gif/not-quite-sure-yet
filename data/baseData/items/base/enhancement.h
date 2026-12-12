#pragma once
#include <string>
#include "itemBase.h"
class Enhancement : public Item {
        public:
        std::unique_ptr<Item> appliedItem;
        inline static  int enhancementSlotStackLimit = 1;
        explicit Enhancement(int itemAmount);
        virtual void onApply(std::unique_ptr<Item> appliedItemArg);
        virtual void onRemove();

        protected:
        int damage_calculator(int percentIncrease, int flatIncrease, bool flatDmgBeforeBool, bool exponentialSelfBool, int currentDmg, int reps);
};