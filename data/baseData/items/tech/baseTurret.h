#pragma once
#include "../base/itemBase.h"

class BaseTurret : public Item {
public:
    std::unique_ptr<Item> base;
    std::unique_ptr<Item> barrel;
    std::unique_ptr<Item> chamber;
    std::unique_ptr<Item> ammoCase;
};