/*
** EPITECH PROJECT, 2025
** bs
** File description:
** Client
*/

#include "../include/Client.hpp"
#include "../include/Server.hpp"

Client::Client(int fd, int id): _socket(Socket(fd)), _id(id) {}

int Client::getClientId() const {
    return this->_id;
}

void Client::setClientId(int id) {
    this->_id = id;
}

Socket &Client::getClientSocket() {
    return this->_socket;
}

void Client::sendMessage(const std::string &message) {
    this->_socket.sendMessage(message);
}

Client::~Client() {}