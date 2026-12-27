#ifndef MCSERVER_NETWORKHANDLER_H
#define MCSERVER_NETWORKHANDLER_H

//for server
#include <algorithm>
#include "Network/NetSocket.h"

#include <thread>
#include <vector>
#include <queue>
#include <memory>
#include <mutex>

#include "Client.h"
#include "Util/SafeQueue.hpp"

#define DEFAULT_BUFLEN 1024
#define NETWORK_PORT "25565"
#define NETWORK_ADDR "127.0.0.1"

enum NetworkStatus {
    ENGAGED, INIT, ERR_STARTUP, ERR_ADDRINFO, ERR_NEWSOCK, ERR_BIND, ERR_LISTEN
};

class NetworkHandler {

    std::thread networkThread;
    std::mutex clientMutex;
    //std::atomic<bool> hasClient;
    std::vector<std::shared_ptr<Client>> clients;
    //std::queue<std::shared_ptr<Client>> clientsQueue;
    SafeQueue<std::shared_ptr<Client>> clientsQueue;


    SOCKET ListenSocket;
    WSADATA wsadata;
    int iResult;
    struct addrinfo *result;
    struct addrinfo hints;

    void _engage();

    std::atomic<bool> sendKeepAlive = false;

public:
    NetworkStatus status;

    NetworkHandler();
    ~NetworkHandler();

    void engage();
    void handleSafety();
    void handleUpdates();
    void handleDistributions();
    void distributeUpdate(Update::TypedUpdate update);

    void disconnectAll();
};


#endif //MCSERVER_NETWORKHANDLER_H