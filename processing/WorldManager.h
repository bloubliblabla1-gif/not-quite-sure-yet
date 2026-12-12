#pragma once
#include "../data/baseData/items/base/itemBase.h"
#include "../data/baseData/blocks/base/baseBlock.h"
#include "../data/baseData/entities/base/entityBase.h"
#include "../data/baseData/blocks/naturalBlocks/Altar.h"


class World {
    public:
    std::unordered_map<int, std::vector<std::unique_ptr<Block>>> blocks;
    int chunk_width = 16;
    int chunk_height = 16;
    std::vector<Entity> entities;
    std::unordered_map<int, std::vector<pos>> updateLists;
    std::vector<int> updateListsToUpdate;

    float currentDifficulty;
    int progressPercentage;

    int tick; //0-30 inclusive

    std::string difficultyMode;
    int seed;
    float gravity;
    int chunkWidth;
    int chunkHeight;
    int blockWidth;
    int blocHeight;

    std::vector<Altar>;

    void spawnObjects(int x, int y);

    void updateUpdateLists();

    Block getBlock;
};