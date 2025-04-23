/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Client
*/

#ifndef CLIENT_HPP_
    #define CLIENT_HPP_

#include "../common/Socket.hpp"
#include "../common/PacketArena.hpp"
#include "../common/state/GameState.hpp"
#include "graphics/SFML.hpp"
#include "../common/CommandFactory.hpp"
#include "command/ClientCommand.hpp"
#define COMM_REFRESH_RATE 60

class Client {
    public:
        Client(const std::string &address, int port, bool debug);
        ~Client();
        int run();
        int runConnection();
        int connectServer(const std::string &address, int port);
        void disconnect();
    private:
        void sendPackets();
        void sendGamePackets();
        void sendLobbyPackets();
        void sendGameOverPackets();
        void setupFactory();
        int  readConnection();
        Socket _socket;
        SFML _app;
        GameState _gameState;
        CommandFactory<ClientCommand> _commandFactory;
        PacketArena _packetArena;
        bool _debug;
};


#endif /* !CLIENT_HPP_ */
