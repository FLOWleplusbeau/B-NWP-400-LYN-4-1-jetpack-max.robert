/*
** EPITECH PROJECT, 2025
** bs
** File description:
** ClientHandler
*/

#include "ClientHandler.hpp"

ClientHandler::ClientHandler(int fd, int id): _socket(Socket(fd)), _id(id) {}
ClientHandler::~ClientHandler() {}

int ClientHandler::getId() const {
    return this->_id;
}

void ClientHandler::setId(int id) {
    this->_id = id;
}

Socket &ClientHandler::getSocket() {
    return this->_socket;
}

void ClientHandler::sendMessage(const std::string &message) {
    this->_socket.sendMessage(message);
}

void ClientHandler::disconnect() {
    this->_socket.closeSocket();
}

PacketArena &ClientHandler::getPacketArena() {
    return this->_packetArena;
}