/*
** EPITECH PROJECT, 2025
** bs
** File description:
** clients
*/

#ifndef BS_CLIENT_HPP
    #define BS_CLIENT_HPP

    #include <netinet/in.h>
    #include "../../shared/include/Socket.hpp"

class Server;

class ClientHandler {
    public:
        ClientHandler(int fd, int id);
        ~ClientHandler();
        int getId() const;
        void setId(int id);
        Socket &getSocket();
        void sendMessage(const std::string &message);
        void disconnect();
    private:
        int _id;
        Socket _socket;
        struct sockaddr_in _addr;
};

#endif //BS_ClientHandler_HPP