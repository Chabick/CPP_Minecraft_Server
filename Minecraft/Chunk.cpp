#include "Chunk.h"

#include "Systems/ChunkManagement.h"
#include "Util/BlockUtils.h"

namespace MC {
    Chunk::Chunk(int8_t height) {
        this->height = height;
        blockTypes = std::vector<BlockType>({BlockType::air});
    }

    Chunk::~Chunk() = default;

    ChunkColumn::ChunkColumn(ChunkColumnLocation location)
        : location(location) {
        this->chunks = new std::unordered_map<int8_t, Chunk*>();
    }

    ChunkColumn::~ChunkColumn() {
        saveAndWrite();

        //delete all entries in Chunk, because c++ can't do something this simple automatically :)
        for (auto& [h, chunk] : *chunks) {
            delete chunk;
        }
        delete chunks;
    }

    void ChunkColumn::saveAndWrite() {
        //Idk how I want to do this
        //TODO: think about how to do this
    }

    BlockType ChunkColumn::getBlockAt(int x, int y, int z) {
        return getBlockAt({x, y, z});
    }

    BlockType ChunkColumn::getBlockAt(BlockLocation loc) {
        return getBlockAtLocal(loc.x, loc.y, loc.z, loc.chunk.z);
    }

    BlockType ChunkColumn::getBlockAtLocal(uint8_t x, uint8_t y, uint8_t z, uint8_t h) {
        if (!chunks->contains(h)) {
            loadChunk(h);
        }

        Chunk* chunk = chunks->at(h);
        uint8_t palletIndex = chunk->blocks[x+y*16+z*256];
        return chunk->blockTypes[palletIndex];
    }

    void ChunkColumn::setBlockAt(BlockLocation loc, BlockType type) {
        setBlockAtLocal(loc.x, loc.y, loc.z, loc.chunk.z, type);
    }

    void ChunkColumn::setBlockAt(int x, int y, int z, BlockType type) {
        setBlockAt({x, y, z}, type);
    }

    void ChunkColumn::setBlockAtLocal(uint8_t x, uint8_t y, uint8_t z, uint8_t h, BlockType type) {
        if (!chunks->contains(h)) {
            loadChunk(h);
        }

        Chunk* chunk = chunks->at(h);
        uint8_t palletIndex = Util::BlockUtils::getOrAddBlockType(&chunk->blockTypes, type);
        chunk->blocks[x+y*16+z*256] = palletIndex;
    }

    void ChunkColumn::loadChunk(int8_t h) {
        Chunk* chunk = new Chunk(h);
        System::ChunkManagement::loadChunk({location.x, location.y, h}, chunk->blocks, &chunk->blockTypes);

        for (uint8_t i : chunk->blocks) {
            if (i != 0) chunk->blockCount++;
        }

        chunks->insert({h, chunk});
    }

    const uint8_t* const ChunkColumn::_exposeBlocks(int8_t height) {
        if (!chunks->contains(height)) {
            this->loadChunk(height);
        }

        return chunks->at(height)->blocks;
    }

    std::vector<BlockType> ChunkColumn::getBlockTypes(int8_t height) { //TODO: possible for faster methods
        if (!chunks->contains(height)) {
            this->loadChunk(height);
        }

        return {chunks->at(height)->blockTypes};
    }

    const ChunkColumnLocation& ChunkColumn::getLocation() const {
        return location;
    }

    uint16_t ChunkColumn::getBlockCount(int8_t height) const {
        if (!chunks->contains(height)) return 0;
        return chunks->at(height)->blockCount;
    }
}
