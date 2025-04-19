/*
** EPITECH PROJECT, 2025
** jetpack
** File description:
** Socket
*/

#include "Socket.hpp"
#include <stdexcept>
#include <vector>
#include <iostream>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <sys/socket.h>
#include <poll.h>

Socket::Socket() {
    this->_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (this->_fd < 0) {
        throw std::runtime_error("Socket creation error");
    }
    std::cout << "Socket created: " << this->_fd << std::endl;
}

Socket::Socket(int sock) : _fd(sock) {
    if (this->_fd < 0) {
        throw std::runtime_error("Invalid socket descriptor");
    }
}

Socket::~Socket() {
    this->closeSocket();
}

void Socket::connectAddress(const std::string &address, int port) {
    sockaddr_in serv_addr{};
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);

    if (inet_pton(AF_INET, address.c_str(), &serv_addr.sin_addr) <= 0) {
        throw std::runtime_error("Invalid address/Address not supported");
    }

    if (connect(this->_fd , reinterpret_cast<struct sockaddr *>(&serv_addr), sizeof(serv_addr)) < 0) {
        throw std::runtime_error("Connection Failed");
    }
}

void Socket::bindPort(int port) {
    if (this->_fd  < 0) {
        throw std::runtime_error("Invalid socket descriptor");
    }

    int opt = 1;
    std::cout << "Setting socket options: " << this->_fd  << std::endl;
    if (setsockopt(this->_fd , SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        throw std::runtime_error("Failed to set socket options");
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    std::cout << "Binding to port: " << port << std::endl;
    if (bind(this->_fd , reinterpret_cast<struct sockaddr *>(&addr), sizeof(addr)) < 0) {
        perror("bind");
        throw std::runtime_error("Bind error");
    }
}

void Socket::startListening(int backlog) {
    if (listen(this->_fd , backlog) < 0) {
        throw std::runtime_error("Listen error");
    }
}

int Socket::getSocketFd() const {
    return this->_fd ;
}

std::string Socket::receive(size_t bufferSize) {
    std::vector<char> buffer(bufferSize);
    ssize_t bytesRead = read(this->_fd , buffer.data(), bufferSize);
    if (bytesRead < 0) {
        throw std::runtime_error("Read error");
    }
    return std::string(buffer.data(), bytesRead);
}

void Socket::sendMessage(const std::string &message) {
    ssize_t bytesSent = write(this->_fd , message.c_str(), message.size());
    if (bytesSent < 0) {
        throw std::runtime_error("Send error");
    }
}

void Socket::closeSocket() {
    if (this->_fd  >= 0) {
        close(this->_fd );
        this->_fd  = -1;
    }
}

bool Socket::isReadable(int timeout_ms) const {
    struct pollfd pfd;
    pfd.fd = this->_fd;
    pfd.events = POLLIN;
    pfd.revents = 0;

    std::cout << "Checking if socket is readable: " << this->_fd << std::endl;
    int ret = poll(&pfd, 1, timeout_ms);
    return pfd.revents & POLLIN;
}