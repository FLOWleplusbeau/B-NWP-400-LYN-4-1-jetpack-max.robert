/*
** EPITECH PROJECT, 2025
** bs
** File description:
** Server
*/

#include "../include/ClientHandler.hpp"
#include "../include/Server.hpp"
#include "../../shared/include/Socket.hpp"
#include "../../shared/include/Packet.hpp"
#include <chrono>
#include <stdexcept>
#include <iostream>

Server::Server(int port) {
    this->_socket.bindPort(port);
    this->_socket.startListening(MAX_CLIENT);
    this->_fds[0].fd = this->_socket.getSocketFd();
    this->_fds[0].events = POLLIN;
    this->_nbClients = 1;
    this->_index = 0;
}

std::shared_ptr<ClientHandler> Server::getClient(int i) {
    return this->_clientsList[i];
}

void Server::addClient(std::shared_ptr<ClientHandler> newClient) {
    this->_fds[this->_nbClients].fd = newClient->getSocket().getSocketFd();
    this->_fds[this->_nbClients].events = POLLIN;
    this->_nbClients++;
    this->_clientsList.push_back(newClient);
}

void Server::removeClient(int index) {
    if (index < 0 || index >= this->_nbClients - 1) {
        std::cerr << "Error: Invalid client index " << index << std::endl;
        return;
    }

    this->_clientsList[index]->disconnect();
    this->_clientsList.erase(this->_clientsList.begin() + index);

    for (int i = index; i < this->_nbClients - 1; i++) {
        this->_fds[i].fd = this->_fds[i + 1].fd;
        this->_fds[i].events = this->_fds[i + 1].events;
    }

    this->_nbClients--;
    this->_fds[this->_nbClients].fd = -1; // Mark the last slot as unused
}

int Server::getClientLength() const {
    return this->_clientsList.size();
}

int Server::getServerSocket() const {
    return this->_socket.getSocketFd();
}

void Server::broadcastMessage(const std::string &message) {
    for (std::shared_ptr<ClientHandler> client : this->_clientsList) {
        client->sendMessage(message);
    }
}

void Server::serverLoop() {
    int ret;
    int left = 0;
    auto start = std::chrono::high_resolution_clock::now();

    while (1) {
        this->handleConnections();
        auto now = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = now - start;
        if (elapsed.count() > 1) {
            start = now;
            if (left == 0) {
                Packet packet;
                packet.writeInt(1);
                this->broadcastMessage(packet.getStringData());
                left = 1;
                packet.printBytes();
            } else {
                Packet packet;
                packet.writeInt(2);
                this->broadcastMessage(packet.getStringData());
                left = 0;
                packet.printBytes();
            }
        }
    }
}

void Server::handleConnections() {
    int ret = poll(this->_fds, MAX_CLIENT + 1, -1);

    if (ret == -1) {
        perror("poll");
        return;
    }
    for (int i = 0; i < this->_nbClients; i++) {
        if (this->_fds[i].revents & POLLIN) {
            if (this->_fds[i].fd == this->_socket.getSocketFd()) {
                handleNewConnection();
            } else {
                handleClientMessage(i);
            }
        }
        this->_index = i;
    }
}

void Server::handleNewConnection() {
    socklen_t lenAddr = sizeof(this->_addr);
    int clientFd = accept(this->getServerSocket(), reinterpret_cast<struct sockaddr *>(&this->_addr), &lenAddr);

    if (clientFd < 0) {
        throw std::runtime_error("Failed to accept client connection");
    }
    int clientId = this->_nbClients;;

    std::shared_ptr<ClientHandler> client = std::make_shared<ClientHandler>(clientFd, clientId);
    this->addClient(client);
    std::string str = "ID " + std::to_string(client->getId()) + "\r\n";

    client->sendMessage(str);
}

void Server::handleClientMessage(int i) {
    char buffer[1024] = {0};
    ssize_t bytes = recv(this->_fds[i].fd, buffer, sizeof(buffer), 0);
    if (bytes <= 0) {
        std::cout << "Removing client " << i << std::endl;
        removeClient(i - 1);
        std::cout << "Client " << i << " disconnected" << std::endl;
    }
}

Server::~Server() {}
