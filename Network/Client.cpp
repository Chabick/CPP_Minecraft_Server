#include "Network/Client.h"

#include "packetHandler.h"
#include "Types/TVarInt.h"

#include <chrono>

#include "Systems/PlayerManagement.h"
#include "Util/Logger.h"

Client::Client()
    : socket(INVALID_SOCKET), status(Client::Status::CLIENT_ERR) {}

Client::Client(const Client &client) {
    this->socket = client.socket;
    this->status = client.status;
    //TODO: Maybe causes an error where the client handler thread disappears
    this->handler = client.handler;
    this->updateHandler = client.updateHandler;
}

Client::Client(SOCKET socket)
 : socket(socket), status(Client::Status::NONE) {
    handler = new std::thread(&Client::handle, this);
    updateHandler = new std::thread(&Client::handleUpdate, this);
}

Client::~Client() {
    //TODO: check for disconnect, then fr
    //player already deleted
    if (!isInternClosed()) {
        _closeIntern(1);
        lgdb("Connection closed by destructor");
    }
    if (handler->joinable()) {
        handler->join();
    }
    if (updateHandler->joinable()) {
        updateHandler->join();
    }

    delete handler;
    delete updateHandler;
}

void Client::disconnect() {
    //TODO: safe all important data
    _closeIntern(0);
}

void Client::operator=(const Client &client) {
    this->socket = client.socket;
    this->status = client.status;
    this->handler = client.handler;
    this->updateHandler = client.updateHandler;
}

void Client::handleUpdate() {
    try {
        while (!this->internClosed) {
            while (this->status != Client::Status::PLAY && !this->isInternClosed()) {
                std::this_thread::sleep_for(std::chrono::microseconds(5));
            };
            if (this->isInternClosed()) return; //fix for a random stop of the main thread
            std::unique_lock<std::mutex> lock(updateHandlerMutex);
            updateHandlerCondition.wait(lock, [this]() {return !this->clientUpdates.empty()/*this->hasClientUpdates == true*/ || this->isInternClosed();}); //needs the check bc atomic
            if (this->isInternClosed()) return;
            while (this->hasPacket) {std::this_thread::sleep_for(std::chrono::microseconds(5));}
            SuspendThread(reinterpret_cast<HANDLE>(this->handler->native_handle())); //TODO: change to something that also works on linux

            //handle update
            clientUpdatesMutex.lock();
            while (!this->clientUpdates.empty()) {
                std::shared_ptr<Update::TypedUpdate> update = this->clientUpdates.front();
                this->clientUpdates.pop();
                switch (update->type) {
                    case Update::Type::ADDPLAYER: {
                        auto response = sendPacket(this, PacketHandler::PacketType::ADDPLAYER, update);
                        if (response == PacketHandler::CLOSE) {
                            /*this->internClosed = true;
                            this->handler->join();*/ //_closeIntern does the same but better and more
                            _closeIntern(2);
                            return;
                        }
                        break;
                    }

                    case Update::Type::KEEPALIVE: {
                        auto response = sendPacket(this, PacketHandler::PacketType::KEEPALIVE, nullptr);
                        if (response == PacketHandler::CLOSE) {
                            _closeIntern(3);
                            return;
                        }
                        break;
                    }

                    case Update::BLOCKUPDATE: {
                        MC::EntityLocation* loc = this->player->location;
                        if (!update->blockUpdate.loc->insideCubedRange(loc->x, loc->y, loc->z, 16*(MC::SWorldConfig::view_distance+1))) break;
                        auto response = sendPacket(this, PacketHandler::PacketType::BLOCKUPDATE, update);
                        if (response == PacketHandler::CLOSE) {
                            _closeIntern(4);
                            return;
                        }
                        break;
                    }

                    case Update::NONTYPE: break;
                }
            }
            clientUpdatesMutex.unlock();

            ResumeThread(reinterpret_cast<HANDLE>(this->handler->native_handle()));
        }
    } catch (const std::exception &e) {
        fprintf(stderr, "HANDLEUPDATE: %s\n", e.what());
    }
}

void Client::handle() {
    printf("[C] Connection Handled\n");
    while (!this->internClosed) {
        try {
            int length = readVarIntRaw(this->socket);
            this->hasPacket = true; //pause client update handler
            int packet_id = readVarIntRaw(this->socket);
            PacketHandler::HandlerResponse response = handlePacket(this, packet_id, length);
            if (response == PacketHandler::CLOSE) {
                this->_closeIntern(5);
                return;
            }
            this->hasPacket = false;
        } catch (std::runtime_error &e) {
            //TODO: disconnect or coordinate with destructor
            printf("[E] An error occurred while trying to handle packet!\n");
            printf(e.what());
            printf("\n");

            this->_closeIntern(6);
            break;
        } catch (std::exception &e) {
            printf("[E] A critical error occurred, that couldn't be handled!\n");
            printf(e.what());
            printf("\nResolving by shutting down client connection!\n");

            this->_closeIntern(7);
            break;
        }
    }
    printf("[C] Connection broken\n");
}

void Client::_closeIntern(int i) {
    //TODO: do additional closing stuff
    internClosed = true;
    shutdown(socket, SD_BOTH);
    closesocket(socket);
    updateHandlerCondition.notify_all();
    //printf("[C] Connection Closed:%d \n", i);
    infoc("Connection Closed");
    if (this->player != nullptr) {
        System::PlayerManagement::unregisterPlayer(playerId);
    }
}

void Client::createPlayer(uint8_t uuid[]) {
    this->player = new MC::Player(uuid, this);
    this->playerId = System::PlayerManagement::registerPlayer(this->player);
}
