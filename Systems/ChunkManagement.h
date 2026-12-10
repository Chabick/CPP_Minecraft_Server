#ifndef MCSERVER_CHUNKMANAGEMENT_H
#define MCSERVER_CHUNKMANAGEMENT_H
#include <memory>
#include <unordered_map>
#include <vector>

#include "Minecraft/Location.h"

namespace MC {
    class ChunkColumn;
    class Chunk;
    enum class BlockType : uint32_t;
};

namespace System {
    class ChunkManagement {
        friend class ChunkT;
        friend class MC::ChunkColumn;

    private:
        class ChunkData; //just placeholder
        using ColumnData = std::shared_ptr<MC::ChunkColumn>;


    public:
        class ChunkT { //AccessGuard
            friend class ChunkManagement;
            friend class MC::Chunk;

        public:
            ChunkT(const ChunkT&) = delete;
            ChunkT& operator=(const ChunkT&) = delete;

            ChunkT(ChunkT&& other) noexcept = default;

            ~ChunkT();

            ChunkT& operator&(const ChunkT& other) = delete;
            ChunkT& operator&(const ChunkT&& other) = delete;

            MC::ChunkColumn* operator->() const { return data.get(); }
            MC::ChunkColumn& operator*() = delete;

        private:
            ColumnData data;
            ChunkT(ColumnData data);
        };


    private:
        static std::unordered_map<MC::ChunkColumnLocation, ColumnData>* chunks; //all loaded chunks
        static std::vector<MC::ChunkColumnLocation> chunkLocations; //only for faster if loaded checks
        static int usage;

    private:
        static void loadChunkColumn(MC::ChunkColumnLocation location);
        static void loadChunk(MC::ChunkLocation location, uint8_t* blockArray, std::vector<MC::BlockType>* blockTypes);

    public:
        static bool isUsed(MC::ChunkLocation location) = delete; //unused
        static bool isUsed();

        static ChunkT getChunkColumnUnchecked(MC::ChunkColumnLocation location);
        static ChunkT getChunkColumn(MC::ChunkColumnLocation location); //direct getter
        static ChunkT getChunkC(MC::ChunkColumnLocation location); //indirect getter

        static ChunkT getChunkColumn(int32_t x, int32_t y); //indirect getter
        static ChunkT getChunkC(int32_t x, int32_t y); //indirect getter
    };
}

using ChunkT = System::ChunkManagement::ChunkT;

#endif //MCSERVER_CHUNKMANAGEMENT_H