#include "Chunk.h"

#include "Systems/ChunkManagement.h"

namespace MC {
    Chunk::Chunk(int8_t height) {
        this->height = height;
    }

    Chunk::~Chunk() = default;

    ChunkColumn::ChunkColumn(ChunkColumnLocation location)
        : location(location) {
        this->chunks = new std::unordered_map<uint8_t, Chunk*>();
        blockTypes = std::vector<BlockType>({BlockType::air});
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
        return blockTypes[palletIndex];
    }

    void ChunkColumn::loadChunk(int8_t h) {
        Chunk* chunk = new Chunk(h);
        System::ChunkManagement::loadChunk({location.x, location.y, h}, chunk->blocks, &blockTypes);
        chunks->insert({h, chunk});
    }

    std::vector<BlockType> ChunkColumn::getBlockTypes() { //TODO: possible for faster methods
        return {blockTypes};
    }
}
