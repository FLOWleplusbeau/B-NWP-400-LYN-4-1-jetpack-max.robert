/*
** EPITECH PROJECT, 2025
** bs
** File description:
** server
*/

#ifndef BS_SERVER_HPP
    #define BS_SERVER_HPP

    #include <vector>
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
        void addClient(std::shared_ptr<ClientHandler> newClient);
        void removeClient(int index);
        std::shared_ptr<ClientHandler> getClient(int i);
        void serverLoop();
        int getServerSocket() const;
        int getClientLength() const;
        void broadcastMessage(const std::string &message);
    private:
        Socket _socket;
        int _index;
        struct pollfd _fds[MAX_CLIENT + 1];
        struct sockaddr_in _addr;
        std::vector<std::shared_ptr<ClientHandler>> _clientsList;
        int _nbClients;
        void handleConnections();
        void handleNewConnection();
        void handleClientMessage(int i);
};

#endif //BS_SERVER_HPP