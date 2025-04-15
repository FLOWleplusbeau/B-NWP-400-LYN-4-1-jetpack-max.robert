/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Client
*/


#include <iostream>
#include <memory>
#include <thread>
#include <string>
#include "Client.hpp"
#include "../common/Packet.hpp"
#include "../common/PacketArena.hpp"
#include "command/ClientCommand.hpp"
#include "command/Move.hpp"
#include "command/SetId.hpp"
#include "command/ConnectPlayer.hpp"


Client::Client(const std::string &address, int port)
{
    _commandFactory.registerCommand(PacketType::MOVE,
        [](Packet &p) -> std::unique_ptr<ClientCommand> { return std::make_unique<ClientCommandMove>(p); });
    _commandFactory.registerCommand(PacketType::SET_ID,
        [](Packet &p) -> std::unique_ptr<ClientCommand> { return std::make_unique<ClientCommandSetId>(p); });
    _commandFactory.registerCommand(PacketType::CONNECT_PLAYER,
        [](Packet &p) -> std::unique_ptr<ClientCommand> { return std::make_unique<ClientCommandConnectPlayer>(p); });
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
        // std::string message = this->_socket.receive();
        // Packet packet(message.c_str(), message.size());
        // std::unique_ptr<ClientCommand> command = _commandFactory.createCommand(packet);
        // // std::unique_ptr<SetIdCommand> setIdCommand;
        // if (command) {
        //     command->apply(this->_gameState);
        // } else {
        //     std::cerr << "Unknown command type." << std::endl;
        // }
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return -1;
    }
    return 0;
}

void Client::disconnect()
{
    this->_socket.closeSocket();
}

int Client::run()
{
    std::thread connectionThread([this]() { this->runConnection(); });
    connectionThread.detach();
    this->_app.run(this->_gameState);
    return 0;
}

int Client::runConnection()
{
    std::chrono::milliseconds interval(100);
    while (1) {
        std::this_thread::sleep_for(interval);
        std::shared_ptr<PlayerState> currentPlayer = this->_gameState.getPlayer(_gameState.getCurrentPlayerId());
        if (currentPlayer) {
            ClientCommandMove moveCommand(currentPlayer->getId(), currentPlayer->getPositionX(), currentPlayer->getPositionY());
            std::cout << "Current Player: " << currentPlayer->getId() << "Pos: " << currentPlayer->getPositionX() << " " << currentPlayer->getPositionY() << std::endl;
            Packet packet = moveCommand.getPacket();
            this->_socket.sendMessage(packet.getStringData());
        }
        std::string message = this->_socket.receive();
        if (message.empty()) {
            std::cerr << "Server closed the connection." << std::endl;
            break;
        }
        this->_packetArena.addData(message);
        std::vector<Packet> packets = this->_packetArena.getValidPacket();
        for (Packet &packet : packets) {
            std::unique_ptr<ClientCommand> command = _commandFactory.createCommand(packet);

            if (command) {
                command->apply(this->_gameState);
            } else {
                std::cerr << "Unknown command type." << std::endl;
            }
            packet.printBytes();
        }
        // Packet packet(message);
        // std::unique_ptr<ClientCommand> command = _commandFactory.createCommand(packet);
        // if (command) {
        //     command->apply(this->_gameState);
        // } else {
        //     std::cerr << "Unknown command type." << std::endl;
        // }
        // packet.printBytes();
    }
    return 0;
}