/*
** EPITECH PROJECT, 2025
** bs
** File description:
** server
*/

#ifndef BS_SERVER_HPP
    #define BS_SERVER_HPP
    #include <array>
    #include <memory>
    #include <poll.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include "../common/Socket.hpp"
    #include "ClientHandler.hpp"
    #include "../common/CommandFactory.hpp"
    #include "../common/PacketArena.hpp"
    #include "../common/state/GameState.hpp"
    #define MAX_CLIENT 5
    #define COIN 'c'
    #define ELECTRIC_TRAP 'e'

class ServerCommand;

class Server {
    public:
        Server(int port, std::string map, bool debug);
        ~Server();
        int addClient(int clientFd);
        void removeClient(int index);
        void serverLoop();
        int getServerSocket() const;
        void broadcastMessage(const std::string &message);
        void broadcastMessageExlude(const std::string &message, int exclude);
        GameState &getGameState();
    private:
        void handleConnections();
        void handleNewConnection();
        void handleClientMessage(int i);
    private:
        Socket                                                  _socket;
        int                                                     _index;
        struct pollfd                                           _fds[MAX_CLIENT + 1];
        struct sockaddr_in                                      _addr;
        std::array<std::unique_ptr<ClientHandler>, MAX_CLIENT>  _clientsList;
        int                                                     _nbClients;
        CommandFactory<ServerCommand>                           _commandFactory;
        PacketArena                                             _packetArena;
        GameState                                               _gameState;
        std::string                                             _mapPath;
        bool                                                    _debug;
};

#endif //BS_SERVER_HPP