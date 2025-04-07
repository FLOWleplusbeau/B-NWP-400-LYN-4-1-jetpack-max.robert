/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Client
*/

#include "../include/Client.hpp"
#include "../../shared/include/Packet.hpp"
#include <iostream>
#include <thread>
#include <string>


Client::Client()
{
    _id = -1;
}

Client::Client(const std::string &address, int port)
{
    _id = -1;
    if (connectServer(address, port) == -1) {
        std::cerr << "Failed to connect to server." << std::endl;
        exit(84);
    }
}

Client::~Client() {}

int Client::connectServer(const std::string &address, int port)
{

    try {
        this->_socket.connectAddress(address, port);
        std::string message = this->_socket.receive();
        std::cout << "Message from server: " << message << std::endl;
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return -1;
    }
    return 0;
}

int Client::run()
{
    std::thread connectionThread([this]() { this->runConnection(); });
    connectionThread.detach();
    this->_app.run();
    return 0;
}

int Client::runConnection()
{
    while (1) {
        std::string message = this->_socket.receive();
        if (message.empty()) {
            std::cerr << "Server closed the connection." << std::endl;
            break;
        }
        const char *data = message.c_str();
        size_t size = message.size();
        Packet packet(data, size);
        int direction = packet.readInt();
        if (direction == 1) { 
            this->_app.setCubePosition(100, 275);
        }
        if (direction == 2)  {
            this->_app.setCubePosition(600, 275);
        }
        std::cout << "Direction: " << direction << std::endl;
        std::cout << "Data: " << packet.getData() << " Size: " << size << std::endl;
        std::cout << "Received message: " << message << std::endl;
        std::cout << "Received direction: " << atoi(&message.c_str()[3]) << std::endl;
    }
    return 0;
}