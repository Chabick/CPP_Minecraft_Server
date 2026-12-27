#ifndef MCSERVER_CLIENT_H
#define MCSERVER_CLIENT_H

//#include <winsock2.h>
#include "Network/NetSocket.h"
#include <thread>
#include <atomic>
#include <mutex>
#include <queue>
#include <condition_variable>

#include "Minecraft/Minecraft.h"
#include "Util/Update.h"

#include "Systems/IDManagement.h"

struct Client {
    enum Status {
        NONE, HANDSHAKE, CONNECT, CLIENT_ERR, LOGIN, CONFIGURATION, PLAY
    };

    Client();
    Client(const Client& client);
    Client(SOCKET socket);
    ~Client();

    void disconnect();

    std::atomic<bool> hasGlobalUpdates;
    std::mutex globalUpdateMutex;
    std::queue<std::shared_ptr<Update::TypedUpdate>> globalUpdates;

    std::atomic<bool> hasClientUpdates;
    std::mutex clientUpdatesMutex;
    std::queue<std::shared_ptr<Update::TypedUpdate>> clientUpdates;

    void operator=(const Client& client);

    SOCKET socket;
    Client::Status status;
    int pinged = 0;
    bool recv_last_keepalive = true;
    int amount_keep_alive_not_recv = 0;

    std::thread* getHandlerCopy(Client client)
        {return client.handler;};

    std::thread *handler;
    std::thread *updateHandler;

    std::mutex updateHandlerMutex;
    std::condition_variable updateHandlerCondition;
    std::atomic<bool> hasPacket;


    bool isInternClosed() const {return internClosed;}

    //player_settings as long as the player is not implemented
    char view_distance = 16;
    MC::Player* player = nullptr;
    Id playerId = -1;

    void createPlayer(uint8_t uuid[]);
private:
    bool internClosed = false;

    void handle();
    void handleUpdate();
    void _closeIntern(int i);
};


#endif //MCSERVER_CLIENT_H