#pragma once
#include "../../items/base/enhancement.h"
#include "../../items/base/itemBase.h"
#include "../../../../processing/WorldManager.h"
#include "../../../../game.h"
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

class Block
{
    public:
    virtual ~Block() = default;

    inline static std::string texture;
    inline static std::unique_ptr<Item> drop;
    inline static int max_durabilty;
    inline static int explosion_resistance;

    std::vector<std::unique_ptr<Enhancement>> modifiers;
    std::vector<Item> stroredItems;
    int x = 0;
    int y = 0;
    int current_durability = max_durabilty;

    void destroy(const Item& heldItem);
    
    protected:
    inline static World* WORLD_POINTER;
    inline static Game* GAME_MANAGER_POINTER;
    inline static std::string getTexture(const std::string& textureId);
};


struct pos {
    int x;
    int y;
};