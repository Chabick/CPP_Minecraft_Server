#include "Update.h"

#include "Minecraft/Location.h"

namespace Update {
    TypedUpdate::~TypedUpdate() {
        switch (type) {
            case BLOCKUPDATE:
                delete blockUpdate.loc;
                break;

            case ADDPLAYER:
                //delete addPlayer.name;
                //maybe? idk
                break;

            case KEEPALIVE:
            default:
                break;
        }
    }
}
