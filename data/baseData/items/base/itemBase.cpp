#include "itemBase.h"
#include "enhancement.h"
#include <string>

Item::~Item() = default;

void Item::addEnhancement(std::unique_ptr<Enhancement> addedEnhancement) {
    modifiers.push_back(std::move(addedEnhancement));  
};