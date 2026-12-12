#pragma once
#include <string>
#include "../data/baseData/blocks/base/baseBlock.h"

void saveWorld(const BlockWorld& world_blocks, const std::string& fileName);
BlockWorld loadWorld(const std::string& fileName);