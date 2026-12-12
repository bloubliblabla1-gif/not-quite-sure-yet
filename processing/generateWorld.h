#pragma once
#include <string>
#include "../data/baseData/blocks/base/baseBlock.h"

std::unordered_map<int, std::vector<std::unique_ptr<Block>>> generateWorld(int seed);