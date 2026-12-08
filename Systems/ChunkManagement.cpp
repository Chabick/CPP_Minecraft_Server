#include "ChunkManagement.h"

#include <algorithm>

#include "Minecraft/Chunk.h"
#include "Minecraft/BlockTypes.h"
#include "Util/BlockUtils.h"

namespace System {
    bool ChunkManagement::isUsed() {
        return usage > 0;
    }

    ChunkManagement::ChunkT ChunkManagement::getChunkColumnUnchecked(MC::ChunkColumnLocation location) {
        ChunkManagement::ChunkT chunk{ChunkManagement::chunks[location]};
        return chunk;
    }

    ChunkManagement::ChunkT ChunkManagement::getChunkColumn(MC::ChunkColumnLocation location) {
        if (std::ranges::find(chunkLocations, location) == chunkLocations.end()) { //isn't loaded
            loadChunkColumn(location); //INFO: dont forget this loads only the Column data (if its implemented yet) and not all the Chunks
        }
        ChunkManagement::ChunkT chunk{ChunkManagement::chunks[location]};
        return chunk;
    }

    ChunkManagement::ChunkT ChunkManagement::getChunkC(MC::ChunkColumnLocation location) {
        return ChunkManagement::getChunkColumn(location);
    }

    ChunkManagement::ChunkT ChunkManagement::getChunkColumn(int32_t x, int32_t y) {
        return ChunkManagement::getChunkColumn({x, y});
    }

    ChunkManagement::ChunkT ChunkManagement::getChunkC(int32_t x, int32_t y) {
        return ChunkManagement::getChunkColumn(x, y);
    }

    void ChunkManagement::loadChunkColumn(MC::ChunkColumnLocation location) {
        //for now just put up an empty chunk column (has own fetch for chunks) without loading from disk
        ColumnData data = std::make_shared<MC::ChunkColumn>(location);
        chunks[location] = data;
        chunkLocations.push_back(location);
    }

    void ChunkManagement::loadChunk(MC::ChunkLocation location, uint8_t* blockArray, std::vector<MC::BlockType>* blockTypes) {
        uint8_t h = location.z;

        //basic chunk generation method
        //just generate a superflat world
        //I don't know, how I would do this generation for a better world type...
        switch (h) {
            case 0: {
                //bottom for now
                uint8_t bedrock = Util::BlockUtils::getOrAddBlockType(blockTypes, MC::BlockType::bedrock);
                uint8_t dirt = Util::BlockUtils::getOrAddBlockType(blockTypes, MC::BlockType::dirt);

                for (int i = 0; i < 16*16; i++) {
                    blockArray[i] = bedrock;
                }

                for (int i = 16*16; i < 16*16*15; i++) {
                    blockArray[i] = dirt;
                }
            }break;

            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6: {
                uint8_t dirt = Util::BlockUtils::getOrAddBlockType(blockTypes, MC::BlockType::dirt);
                for (int i = 0; i < 16*16*16; i++) {
                    blockArray[i] = dirt;
                }
            }break;

            case 7: { //height of up to +64
                uint8_t dirt = Util::BlockUtils::getOrAddBlockType(blockTypes, MC::BlockType::dirt);
                uint8_t grass = Util::BlockUtils::getOrAddBlockType(blockTypes, MC::BlockType::grass_block);
                for (int i = 0; i < 16*16*15; i++) {
                    blockArray[i] = dirt;
                }

                for (int i = 16*16*15; i < 16*16*16; i++) {
                    blockArray[i] = grass;
                }
            }

            default: {
                uint8_t air = Util::BlockUtils::getOrAddBlockType(blockTypes, MC::BlockType::air);
                for (int i = 0; i < 16*16*16; i++) {
                    blockArray[i] = air;
                }
            }break;
        }
    }

    ChunkManagement::ChunkT::ChunkT(ColumnData data) {
        this->data = data;
        ChunkManagement::usage++;
    }

    ChunkManagement::ChunkT::~ChunkT() {
        ChunkManagement::usage--;
        data.reset();
    }
}
