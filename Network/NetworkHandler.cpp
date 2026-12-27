#include "NetworkHandler.h"

#include <cstdio>
#include <iostream>

#include "Util/Logger.h"

//TODO: add the linux socket init version

#ifndef OS
#define OS WINDOWS //default it
#endif
#if OS == WINDOWS
NetworkHandler::NetworkHandler() {
    clients = std::vector<std::shared_ptr<Client>>();
    ListenSocket = INVALID_SOCKET;

    //Init Winsock
    iResult = WSAStartup(MAKEWORD(2,2), &wsadata);
    if (iResult != 0) {
        printf("WSAStartup failed with error: %d\n", iResult);
        status = ERR_STARTUP;
        return;
    }

    ZeroMemory(&hints, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = AI_PASSIVE;

    //Resolve the server address and port
    iResult = getaddrinfo(NULL, NETWORK_PORT, &hints, &result);
    if (iResult != 0) {
        printf("getaddrinfo failed with error: %d\n", iResult);
        WSACleanup();
        status = ERR_ADDRINFO;
        return;
    }

    //Create a SOCKET for the server to listen for client connections
    ListenSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (ListenSocket == INVALID_SOCKET) {
        printf("socket failed with error: %d\n", WSAGetLastError());
        freeaddrinfo(result);
        WSACleanup();
        status = ERR_NEWSOCK;
        return;
    }

    //Setup the TCP listen socket
    iResult = bind(ListenSocket, result->ai_addr, result->ai_addrlen);
    if (iResult == SOCKET_ERROR) {
        printf("bind failed with error: %d\n", WSAGetLastError());
        freeaddrinfo(result);
        closesocket(ListenSocket);
        WSACleanup();
        status = ERR_BIND;
        return;
    }

    freeaddrinfo(result);

    iResult = listen(ListenSocket, SOMAXCONN);
    if (iResult == SOCKET_ERROR) {
        printf("listen failed with error: %d\n", WSAGetLastError());
        closesocket(ListenSocket);
        WSACleanup();
        status = ERR_LISTEN;
        return;
    }

    status = INIT;
}
#endif

void NetworkHandler::engage() {
    networkThread = std::thread(&NetworkHandler::_engage, this);

    status = ENGAGED;
}

void NetworkHandler::_engage() {
    info("Trying to engage");
    while (true) {
        //Accept a new client connection
        sockaddr *addr = nullptr;
        int *addrlen = nullptr;
        SOCKET cl = accept(ListenSocket, addr, addrlen);
        /*if (addr == nullptr || addrlen == nullptr) {
            printf("[W] Connection Address or AddressLen is NULL. Might result in error.");
        }*/
        info("New Connection from <addr>");
        if (cl == INVALID_SOCKET) {
            printf("[E] Connection accept failed with error: %d\n", WSAGetLastError());
        }

        /*while (hasClient) { //MAYBE FINISHED: optimize thread safety
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            lgdb("NetworkHandler -> Client is still in Use");
        }
        clientsQueue.push(std::make_shared<Client>(cl));
        hasClient = true;*/

        clientsQueue.Produce(std::make_shared<Client>(cl));

        free(addr);
        free(addrlen);
    }
}

void NetworkHandler::handleSafety() {
    try {
        std::shared_ptr<Client> cl;
        if (clientsQueue.Consume(cl)) {
            /*
            while (!clientsQueue.empty()) {
                clients.push_back(clientsQueue.front());
                clientsQueue.pop();
            }
            hasClient = false;
            */
            clients.push_back(cl);
        }

        if (!clients.empty()) {
            auto it = clients.begin();
            while (it != clients.end()) {
                if (it->get()->isInternClosed()) {
                    it = clients.erase(it);
                }
                else {
                    ++it;
                }
            }
        }
    } catch (std::exception &e) {
        std::cout << "Exception in safety handling!" << std::endl;
        std::cout << e.what();
    }
}

NetworkHandler::~NetworkHandler() {}

void NetworkHandler::handleDistributions() {}

void sendUpdate(const std::shared_ptr<Client>& cl, std::shared_ptr<Update::TypedUpdate> update) {
    cl->clientUpdatesMutex.lock();
    cl->clientUpdates.push(update);
    cl->clientUpdatesMutex.unlock();
    cl->updateHandlerCondition.notify_one();
}

void NetworkHandler::handleUpdates() {
    for (std::shared_ptr<Client> client : clients) {
        if (client->hasGlobalUpdates) {
            std::scoped_lock<std::mutex> lock{client->globalUpdateMutex};
            while (!client->globalUpdates.empty()) {
                auto update = client->globalUpdates.front();

                switch (update->type) {
                    case Update::ADDPLAYER: {
                        for (const std::shared_ptr<Client>& cl : clients) {
                            if (&(*client) != &(*cl)) {
                                /*cl->clientUpdatesMutex.lock();
                                cl->clientUpdates.push(update);
                                cl->clientUpdatesMutex.unlock();
                                cl->hasClientUpdates = true;
                                cl->updateHandlerCondition.notify_one();
                                */
                                sendUpdate(cl, update);
                            }
                        }
                        break;
                    }
                    case Update::BLOCKUPDATE: {
                         for (const std::shared_ptr<Client>& cl : clients) {
                             /*cl->globalUpdateMutex.lock();
                             cl->globalUpdates.push(update);
                             cl->globalUpdateMutex.unlock();
                             cl->hasGlobalUpdates = true;
                             cl->updateHandlerCondition.notify_one();
                             */
                             sendUpdate(cl, update);
                         }
                        break;
                    }
                    case Update::KEEPALIVE:// {break;}
                    default: {break;}
                }

                client->globalUpdates.pop();
            }
            client->hasGlobalUpdates = false;
        }

        if (sendKeepAlive) {
            client->clientUpdatesMutex.lock();
            client->clientUpdates.push(std::make_shared<Update::TypedUpdate>(Update::KEEPALIVE, false));
            client->clientUpdatesMutex.unlock();
            client->hasClientUpdates = true;
            client->updateHandlerCondition.notify_one();
        }
    }

    if (sendKeepAlive) sendKeepAlive = false;
}

void NetworkHandler::distributeUpdate(Update::TypedUpdate update) {
    if (update.type == Update::KEEPALIVE) { //special case
        sendKeepAlive = true;
    }
}

void NetworkHandler::disconnectAll() {
    for (std::shared_ptr<Client> c : clients) {
        c->disconnect();
    }
}
