#ifndef MCSERVER_UPDATE_H
#define MCSERVER_UPDATE_H
#include <cstdint>
#include <string>
#include <utility>
#include <variant>

namespace MC {
    class BlockLocation;
    enum class BlockType : uint32_t;
}

namespace Update {
    namespace Data {
        struct _GlobalAddPlayer {
            const char * name;
            uint8_t uuid[16];
        };

        struct _BlockUpdate {
            _BlockUpdate(MC::BlockLocation * loc, MC::BlockType type) : loc(loc), type(type) {};

            MC::BlockLocation * loc;
            MC::BlockType type;
        };
    }

    enum Type {
        ADDPLAYER, KEEPALIVE, BLOCKUPDATE, NONTYPE
    };

    struct TypedUpdate {
        TypedUpdate() : type(NONTYPE) {};
        TypedUpdate(Type type, bool nothing) : type(type), nothing(nothing) {};
        ~TypedUpdate();

        Update::Type type;

        union {
            bool nothing;
            Data::_GlobalAddPlayer addPlayer;
            Data::_BlockUpdate blockUpdate;
        };
    };
}


#endif //MCSERVER_UPDATE_H