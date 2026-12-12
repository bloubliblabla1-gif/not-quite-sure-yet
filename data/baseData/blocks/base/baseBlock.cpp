#include <string>
#include <vector>
#include "../../items/base/enhancement.h"
#include "../../items/base/itemBase.h"
#include "baseBlock.h"

void Block::destroy(const Item& heldItem) {
    GAME_MANAGER_POINTER->spawnObjects(x, y);
}