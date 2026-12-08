#ifndef MCSERVER_CHUNK_H
#define MCSERVER_CHUNK_H

#include <vector>
#include <map>
#include <cstdint>
#include <unordered_map>

#include "BlockTypes.h"
#include "Location.h"

namespace System {
    class ChunkManagement;
}

namespace MC {
    class Chunk {
    public:
        int8_t height; //for optimization: infer the position by the column which has the reference
        uint8_t blocks[4096]{};  //all blocks in chunk; types by index to blockType vector

    public:
        Chunk(int8_t height);
        ~Chunk();
    };

    class ChunkColumn { //they don't need to have all chunks loaded
    private:
        std::unordered_map<uint8_t, Chunk*>* chunks;
        ChunkColumnLocation location;
        std::vector<BlockType> blockTypes;

        void loadChunk(int8_t h);

    public:
        void saveAndWrite();
        ChunkColumn(ChunkColumnLocation location);
        ~ChunkColumn();
        BlockType getBlockAt(BlockLocation loc);
        BlockType getBlockAt(int x, int y, int z);
        BlockType getBlockAtLocal(uint8_t x, uint8_t y, uint8_t z, uint8_t h); //h is the height of the chunk the block is contained in
        std::vector<BlockType> getBlockTypes();
    };
}

#endif //MCSERVER_CHUNK_H