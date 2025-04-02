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

class Client {
    public:
        Client(int fd, int id);
        ~Client();
        int getClientId() const;
        void setClientId(int id);
        Socket &getClientSocket();
        void sendMessage(const std::string &message);

    private:
        int _id;
        Socket _socket;
        struct sockaddr_in _addr;
};

#endif //BS_CLIENT_HPP