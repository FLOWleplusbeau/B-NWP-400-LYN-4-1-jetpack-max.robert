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
    #include "../../shared/include/Socket.hpp"
    #include "ClientHandler.hpp"

    #define MAX_CLIENT 5

class Server {
    public:
        Server(int port);
        ~Server();
        void addClient(int clientFd);
        void removeClient(int index);
        void serverLoop();
        int getServerSocket() const;
        void broadcastMessage(const std::string &message);
    private:
        Socket _socket;
        int _index;
        struct pollfd _fds[MAX_CLIENT + 1];
        struct sockaddr_in _addr;
        std::array<std::unique_ptr<ClientHandler>, MAX_CLIENT> _clientsList;
        int _nbClients;
        void handleConnections();
        void handleNewConnection();
        void handleClientMessage(int i);
};

#endif //BS_SERVER_HPP