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
        //TODO: implement other storage method for chunks with more then 256 different block types
        // maybe with chunk patches (multiple chunks for one chunk) or something similar
        int8_t height; //for optimization: infer the position by the column which has the reference
        uint8_t blocks[4096]{};  //all blocks in chunk; types by index to blockType vector
        std::vector<BlockType> blockTypes;
        uint16_t blockCount = 0; //count of non-air blocks in blocks
        //in 1.21.11 not a necessary field
        //uint16_t fluidCount = 0; //idk why mc wants this number; cur. I dont send this nor use it

    public:
        Chunk(int8_t height);
        ~Chunk();
    };

    class ChunkColumn { //they don't need to have all chunks loaded
    private:
        std::unordered_map<int8_t, Chunk*>* chunks;
        ChunkColumnLocation location;

        void loadChunk(int8_t h);

    public:
        void saveAndWrite();
        ChunkColumn(ChunkColumnLocation location);
        ~ChunkColumn();
        BlockType getBlockAt(BlockLocation loc);
        BlockType getBlockAt(int x, int y, int z);
        BlockType getBlockAtLocal(uint8_t x, uint8_t y, uint8_t z, uint8_t h); //h is the height of the chunk the block is contained in
        void setBlockAt(BlockLocation loc, BlockType type);
        void setBlockAt(int x, int y, int z, BlockType type);
        void setBlockAtLocal(uint8_t x, uint8_t y, uint8_t z, uint8_t h, BlockType type);
        const uint8_t* const _exposeBlocks(int8_t height);
        std::vector<BlockType> getBlockTypes(int8_t height);
        const ChunkColumnLocation& getLocation() const;
        uint16_t getBlockCount(int8_t height) const;
    };
}

#endif //MCSERVER_CHUNK_H