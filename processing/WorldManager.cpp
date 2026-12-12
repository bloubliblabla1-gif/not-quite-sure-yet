#include "WorldManager.h"

void World::updateUpdateLists() {
    updateListsToUpdate.clear();
    for (const auto& [key, _] : updateLists) {
        updateListsToUpdate.push_back(key);
    }
}