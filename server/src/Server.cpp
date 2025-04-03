/*
** EPITECH PROJECT, 2025
** bs
** File description:
** Server
*/

#include "../include/Client.hpp"
#include "../include/Server.hpp"
#include "../../shared/include/Socket.hpp"
#include <stdexcept>
#include <iostream>

Server::Server(int port) {
    this->_socket.bindPort(port);
    this->_socket.startListening(MAX_CLIENT);
    this->_fds[0].fd = this->_socket.getSocketFd();
    this->_fds[0].events = POLLIN;
    this->_nfds = 1;
    this->_index = 0;
}

std::shared_ptr<Client> Server::getClient(int i) {
    return this->_clientsList[i];
}

void Server::addClient(std::shared_ptr<Client> newClient) {
    this->_fds[this->_nfds].fd = newClient->getClientSocket().getSocketFd();
    this->_fds[this->_nfds].events = POLLIN;
    this->_nfds++;
    this->_clientsList.push_back(newClient);
}

int Server::getClientLength() const {
    return this->_clientsList.size();
}

int Server::getServerSocket() const {
    return this->_socket.getSocketFd();
}

void Server::broadcastMessage(const std::string &message) {
    for (std::shared_ptr<Client> client : this->_clientsList) {
        client->sendMessage(message);
    }
}

void Server::serverLoop() {
    int ret;

    while (1) {
        ret = poll(this->_fds, MAX_CLIENT + 1, -1);
        if (ret == -1) {
            perror("poll");
            return;
        }
        for (int i = 0; i <= MAX_CLIENT; i++) {
            if (this->_fds[i].revents & POLLIN) {
                if (this->_fds[i].fd == this->_socket.getSocketFd()) {
                    socklen_t lenAddr = sizeof(this->_addr);
                    int clientFd = accept(this->getServerSocket(), reinterpret_cast<struct sockaddr *>(&this->_addr), &lenAddr);
                    if (clientFd < 0) {
                        throw std::runtime_error("Failed to accept client connection");
                    }
                    int clientId = this->_nfds;
                    std::shared_ptr<Client> client = std::make_shared<Client>(clientFd, clientId);
                    this->addClient(client);
                    std::string str = "ID " + std::to_string(client->getClientId()) + "\r\n";
                    client->sendMessage(str);
                } else {
                    char buffer[1024] = {0};
                    ssize_t bytes = recv(this->_fds[i].fd, buffer, sizeof(buffer), 0);
                    if (bytes <= 2)
                        continue;
                    std::shared_ptr<Client> client = this->getClient(i - 1);
                    std::cout << "Client " << client->getClientId() << " sent: " << buffer << std::endl;
                    this->broadcastMessage("data from clients " + std::to_string(client->getClientId()) + "\r\n");
                }
            }
            this->_index = i;
        }
    }
}

Server::~Server() {}
