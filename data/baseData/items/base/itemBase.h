#pragma once
class Enhancement;
#include <string>
#include <memory>
#include <vector>
#include <unordered_map>
class Item {
    public:
    virtual ~Item();
    std::vector<std::unique_ptr<Enhancement>> modifiers;

    void addEnhancement(std::unique_ptr<Enhancement> addedEnhancement);
    template <typename ClassType, typename Ret, typename... Params, typename... Args>
    void runAction(Ret (ClassType::*fn)(Params...), Args&&... args) {
        for (auto& child : modifiers) {
            if (!child) continue;

            // Only call if this modifier actually is (or derives from) ClassType
            if (auto* target = dynamic_cast<ClassType*>(child.get())) {
                (target->*fn)(std::forward<Args>(args)...);
            }
        }
    }

    inline static int BASE_DAMAGE = 1;
    int currentDamage = BASE_DAMAGE;
    int amount = 1;

    //make sure to set the current damage to the base damage whenever a new modifier is added
};