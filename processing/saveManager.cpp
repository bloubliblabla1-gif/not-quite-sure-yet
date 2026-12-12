#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <typeinfo>
#include <utility>

#include "../external/json.hpp"
#include "../data/baseData/blocks/base/baseBlock.h"
#include "../data/baseData/blocks/tech/basicTurret.h"
#include "../data/baseData/items/tech/baseTurret.h"
#include "../data/baseData/items/enhancement/blockEnhancements/turretBarrelUpgradeUnit.h"

using json = nlohmann::json;

namespace {

class SaveError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

json encodeItem(const Item& item) {
    json encoded{
        {"amount", item.amount},
        {"currentDamage", item.currentDamage},
        {"modifiers", json::array()}
    };

    if (typeid(item) == typeid(Item)) {
        encoded["type"] = "Item";
    } else if (typeid(item) == typeid(BaseTurret)) {
        encoded["type"] = "BaseTurret";
        const auto& turret = static_cast<const BaseTurret&>(item);
        encoded["components"] = {
            {"base", turret.base ? encodeItem(*turret.base) : json(nullptr)},
            {"barrel", turret.barrel ? encodeItem(*turret.barrel) : json(nullptr)},
            {"chamber", turret.chamber ? encodeItem(*turret.chamber) : json(nullptr)},
            {"ammoCase", turret.ammoCase ? encodeItem(*turret.ammoCase) : json(nullptr)}
        };
    } else if (typeid(item) == typeid(Enhancement)) {
        encoded["type"] = "Enhancement";
    } else if (typeid(item) == typeid(BarrelUpgradeUnit)) {
        encoded["type"] = "BarrelUpgradeUnit";
    } else {
        throw SaveError("Cannot save an unregistered item type");
    }

    for (const auto& modifier : item.modifiers) {
        encoded["modifiers"].push_back(
            modifier ? encodeItem(*modifier) : json(nullptr));
    }

    if (const auto* enhancement = dynamic_cast<const Enhancement*>(&item)) {
        encoded["appliedItem"] = enhancement->appliedItem
            ? encodeItem(*enhancement->appliedItem)
            : json(nullptr);
    }

    return encoded;
}

std::unique_ptr<Item> decodeItem(const json& encoded) {
    const auto type = encoded.at("type").get<std::string>();
    const int amount = encoded.at("amount").get<int>();

    std::unique_ptr<Item> item;
    if (type == "Item") {
        item = std::make_unique<Item>();
    } else if (type == "BaseTurret") {
        item = std::make_unique<BaseTurret>();
    } else if (type == "Enhancement") {
        item = std::make_unique<Enhancement>(amount);
    } else if (type == "BarrelUpgradeUnit") {
        item = std::make_unique<BarrelUpgradeUnit>(amount);
    } else {
        throw SaveError("Cannot load unregistered item type: " + type);
    }

    item->amount = amount;
    encoded.at("currentDamage").get_to(item->currentDamage);

    for (const auto& modifier : encoded.at("modifiers")) {
        if (modifier.is_null()) {
            item->modifiers.push_back(nullptr);
            continue;
        }

        auto decodedModifier = decodeItem(modifier);
        auto* enhancement = dynamic_cast<Enhancement*>(decodedModifier.get());
        if (!enhancement) {
            throw SaveError("An Item modifier must have an Enhancement type");
        }
        decodedModifier.release();
        item->modifiers.emplace_back(enhancement);
    }

    if (auto* enhancement = dynamic_cast<Enhancement*>(item.get())) {
        const auto& appliedItem = encoded.at("appliedItem");
        if (!appliedItem.is_null()) {
            enhancement->appliedItem = decodeItem(appliedItem);
        }
    }

    if (type == "BaseTurret") {
        auto& turret = static_cast<BaseTurret&>(*item);
        const auto& components = encoded.at("components");
        if (!components.at("base").is_null()) {
            turret.base = decodeItem(components.at("base"));
        }
        if (!components.at("barrel").is_null()) {
            turret.barrel = decodeItem(components.at("barrel"));
        }
        if (!components.at("chamber").is_null()) {
            turret.chamber = decodeItem(components.at("chamber"));
        }
        if (!components.at("ammoCase").is_null()) {
            turret.ammoCase = decodeItem(components.at("ammoCase"));
        }
    }

    return item;
}

std::unique_ptr<Enhancement> decodeEnhancement(const json& encoded) {
    auto item = decodeItem(encoded);
    auto* enhancement = dynamic_cast<Enhancement*>(item.get());
    if (!enhancement) {
        throw SaveError("A block modifier must have an Enhancement type");
    }
    item.release();
    return std::unique_ptr<Enhancement>(enhancement);
}

json encodeBlock(const Block& block) {
    json encoded{
        {"x", block.x},
        {"y", block.y},
        {"current_durability", block.current_durability},
        {"modifiers", json::array()}
    };

    if (typeid(block) == typeid(Block)) {
        encoded["type"] = "Block";
    } else if (typeid(block) == typeid(BasicTurret)) {
        encoded["type"] = "BasicTurret";
        encoded["r"] = static_cast<const BasicTurret&>(block).r;
    } else {
        throw SaveError("Cannot save an unregistered block type");
    }

    for (const auto& modifier : block.modifiers) {
        encoded["modifiers"].push_back(
            modifier ? encodeItem(*modifier) : json(nullptr));
    }

    return encoded;
}

std::unique_ptr<Block> decodeBlock(const json& encoded) {
    const auto type = encoded.at("type").get<std::string>();

    std::unique_ptr<Block> block;
    if (type == "Block") {
        block = std::make_unique<Block>();
    } else if (type == "BasicTurret") {
        auto turret = std::make_unique<BasicTurret>();
        encoded.at("r").get_to(turret->r);
        block = std::move(turret);
    } else {
        throw SaveError("Cannot load unregistered block type: " + type);
    }

    encoded.at("x").get_to(block->x);
    encoded.at("y").get_to(block->y);
    encoded.at("current_durability").get_to(block->current_durability);

    for (const auto& modifier : encoded.at("modifiers")) {
        block->modifiers.push_back(
            modifier.is_null() ? nullptr : decodeEnhancement(modifier));
    }

    return block;
}

json encodeWorld(const BlockWorld& world) {
    json encoded = json::array();
    for (const auto& [id, blocks] : world) {
        json sector{
            {"id", id},
            {"blocks", json::array()}
        };
        for (const auto& block : blocks) {
            if (!block) {
                throw SaveError("Cannot save a null block");
            }
            sector["blocks"].push_back(encodeBlock(*block));
        }
        encoded.push_back(std::move(sector));
    }
    return encoded;
}

BlockWorld decodeWorld(const json& encoded) {
    if (!encoded.is_array()) {
        throw SaveError("World data must be a JSON array");
    }

    BlockWorld world;
    for (const auto& sector : encoded) {
        const int id = sector.at("id").get<int>();
        auto& blocks = world[id];
        for (const auto& block : sector.at("blocks")) {
            blocks.push_back(decodeBlock(block));
        }
    }
    return world;
}

} // namespace

void saveWorld(const BlockWorld& world_blocks, const std::string& fileName) {
    try {
        const std::string serialized = encodeWorld(world_blocks).dump(2);
        std::ofstream out(fileName);
        if (!out) {
            std::cerr << "Failed to open file for writing: " << fileName << '\n';
            return;
        }
        out << serialized << '\n';
        if (!out) {
            std::cerr << "Failed to write world file: " << fileName << '\n';
            return;
        }
        std::cout << serialized << '\n';
    } catch (const SaveError& e) {
        std::cerr << "Failed to save world file '" << fileName << "': " << e.what() << '\n';
    }
}

BlockWorld loadWorld(const std::string& fileName) {
    std::ifstream in(fileName);
    if (!in) {
        std::cerr << "Failed to open file for reading: " << fileName << '\n';
        return {};
    }

    try {
        json parsed;
        in >> parsed;
        return decodeWorld(parsed);
    } catch (const json::exception& e) {
        std::cerr << "Failed to parse world file '" << fileName << "': " << e.what() << '\n';
    } catch (const SaveError& e) {
        std::cerr << "Failed to load world file '" << fileName << "': " << e.what() << '\n';
    }
    return {};
}