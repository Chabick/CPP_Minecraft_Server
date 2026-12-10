#include "BlockUtils.h"

#include "Minecraft/BlockTypes.h"

namespace Util {
    uint8_t BlockUtils::getOrAddBlockType(std::vector<MC::BlockType> *blockTypes, MC::BlockType type) {
        uint8_t id = 0;
        while (true) {
            if (blockTypes->size() <= id) {
                blockTypes->push_back(type);
                return id;
            }
            if (blockTypes->at(id) == type) {
                return id;
            }
            id++;
        }
    }
}
