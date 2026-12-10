#ifndef MCSERVER_BLOCKUTILS_H
#define MCSERVER_BLOCKUTILS_H
#include <cstdint>
#include <vector>

namespace MC {
    enum class BlockType : uint32_t;
}

namespace Util {
    class BlockUtils {
    public:
        static uint8_t getOrAddBlockType(std::vector<MC::BlockType>* blockTypes, MC::BlockType type);
    };
} // MC

#endif //MCSERVER_BLOCKUTILS_H