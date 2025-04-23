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
#include "command/Coin.hpp"
#include "command/Dead.hpp"
#include "command/End.hpp"
#include "command/Map.hpp"
#include "command/Move.hpp"
#include "command/Ready.hpp"
#include "command/SetId.hpp"
#include "command/ConnectPlayer.hpp"
#include "command/Speed.hpp"
#include "command/Start.hpp"


Client::Client(const std::string &address, int port, bool debug): _debug(debug)
{
    setupFactory();
    if (connectServer(address, port) == -1) {
        std::cerr << "Failed to connect to server." << std::endl;
        exit(84);
    }
    std::cout << "Client started connected to " << address << " on port " << port << std::endl;
}

Client::~Client() {}

void Client::setupFactory() {
    _commandFactory.registerCommand(PacketType::MOVE,
        [](Packet &p) -> std::unique_ptr<ClientCommand>
        { return std::make_unique<ClientCommandMove>(p); });
    _commandFactory.registerCommand(PacketType::SET_ID,
        [](Packet &p) -> std::unique_ptr<ClientCommand>
        { return std::make_unique<ClientCommandSetId>(p); });
    _commandFactory.registerCommand(PacketType::CONNECT_PLAYER,
        [](Packet &p) -> std::unique_ptr<ClientCommand>
        { return std::make_unique<ClientCommandConnectPlayer>(p); });
    _commandFactory.registerCommand(PacketType::MAP,
        [](Packet &p) -> std::unique_ptr<ClientCommand>
        { return std::make_unique<ClientCommandMap>(p); });
    _commandFactory.registerCommand(PacketType::READY,
        [](Packet &p) -> std::unique_ptr<ClientCommand>
        { return std::make_unique<ClientCommandReady>(p); });
    _commandFactory.registerCommand(PacketType::START,
        [](Packet &p) -> std::unique_ptr<ClientCommand>
        { return std::make_unique<ClientCommandStart>(p); });
    _commandFactory.registerCommand(PacketType::SPEED,
        [](Packet &p) -> std::unique_ptr<ClientCommand>
        { return std::make_unique<ClientCommandSpeed>(p); });
    _commandFactory.registerCommand(PacketType::COLLECT_COIN,
        [](Packet &p) -> std::unique_ptr<ClientCommand>
        { return std::make_unique<ClientCommandCoin>(p); });
    _commandFactory.registerCommand(PacketType::DEAD,
        [](Packet &p) -> std::unique_ptr<ClientCommand>
        { return std::make_unique<ClientCommandDead>(p); });
    _commandFactory.registerCommand(PacketType::END,
        [](Packet &p) -> std::unique_ptr<ClientCommand>
        { return std::make_unique<ClientCommandEnd>(p); });
}

int Client::connectServer(const std::string &address, int port)
{

    try {
        this->_socket.connectAddress(address, port);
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
    std::chrono::milliseconds interval(1000 / COMM_REFRESH_RATE);
    while (1) {
        std::this_thread::sleep_for(interval);
        sendPackets();
        if (this->readConnection() == -1) {
            std::cerr << "Error reading connection." << std::endl;
            break;
        }
    }
    return 0;
}

void Client::sendPackets()
{
    switch (this->_gameState.getState()) {
        case GameState::LOBBY:
            sendLobbyPackets();
            break;
        case GameState::GAME:
            sendGamePackets();
            break;
        case GameState::GAMEOVER:
            sendGameOverPackets();
            break;
    }
}

void Client::sendGamePackets()
{
    std::shared_ptr<PlayerState> currentPlayer = this->_gameState.getPlayer(_gameState.getCurrentPlayerId());
    if (currentPlayer) {
        ClientCommandMove moveCommand(currentPlayer->getId(), currentPlayer->getPositionX(), currentPlayer->getPositionY());
        Packet packet = moveCommand.getPacket();
        this->_socket.sendMessage(packet.getStringData());
        ClientCommandSpeed speedCommand(currentPlayer->getId(), currentPlayer->getSpeed(),
            currentPlayer->getState() == PlayerState::State::JETPACK ? 1 : 0);
        Packet speedPacket = speedCommand.getPacket();
        this->_socket.sendMessage(speedPacket.getStringData());
        if (_debug) {
            moveCommand.print(true);
            speedCommand.print(true);
        }
    }
}

void Client::sendLobbyPackets()
{
    std::shared_ptr<PlayerState> currentPlayer = this->_gameState.getPlayer(_gameState.getCurrentPlayerId());
    if (currentPlayer) {
        ClientCommandReady command(currentPlayer->getId(), currentPlayer->isReady());
        Packet packet = command.getPacket();
        this->_socket.sendMessage(packet.getStringData());
        if (_debug)
            command.print(true);
    }
}
void Client::sendGameOverPackets()
{}

int Client::readConnection()
{
    if (!this->_socket.isReadable(0))
        return 0;

    std::string message = this->_socket.receive();
    if (message.empty()) {
        std::cerr << "Server closed the connection." << std::endl;
        return -1;
    }
    this->_packetArena.addData(message);
    std::vector<Packet> packets = this->_packetArena.getValidPacket();
    for (Packet &packet : packets) {
        std::unique_ptr<ClientCommand> command = _commandFactory.createCommand(packet);

        if (command) {
            command->apply(this->_gameState);
            if (_debug) {
                command->print(false);
            }
        } else {
            std::cerr << "Unknown command type." << std::endl;
            packet.printBytes();
        }

    }
    return 0;
}