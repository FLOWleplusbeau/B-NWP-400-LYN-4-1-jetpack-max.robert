/*
** EPITECH PROJECT, 2025
** jetpack
** File description:
** Socket
*/

#ifndef SOCKET_HPP_
    #define SOCKET_HPP_

    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <netinet/in.h>
    #include <unistd.h>
    #include <string>

class Socket {
    public:
        Socket();
        Socket(int sock);
        ~Socket();
        void connectAddress(const std::string &address, int port);
        void bindPort(int port);
        void startListening(int backlog);
        int getSocketFd() const;
        std::string receive(size_t bufferSize = 1024);
        void sendMessage(const std::string &message);
        void closeSocket();
        bool isReadable(int timeout = -1) const;
    private:
        int _fd = -1;
        sockaddr_in addr{};
};

#endif /* !SOCKET_HPP_ */
