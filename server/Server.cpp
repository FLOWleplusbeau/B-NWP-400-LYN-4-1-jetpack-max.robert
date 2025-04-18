/*
** EPITECH PROJECT, 2025
** bs
** File description:
** Server
*/

#include "ClientHandler.hpp"
#include "Server.hpp"
#include "../common/Socket.hpp"
#include "../common/Packet.hpp"
#include "command/ConnectPlayer.hpp"
#include "command/Move.hpp"
#include "command/ServerCommand.hpp"
#include "command/SetId.hpp"
#include "../common/command/CommandMap.hpp"
#include <chrono>
#include <iostream>
#include <fstream>

Server::Server(int port, std::string map, bool debug): _mapPath(map), _debug(debug) {
    this->_socket.bindPort(port);
    this->_socket.startListening(MAX_CLIENT);
    this->_fds[0].fd = this->_socket.getSocketFd();
    this->_fds[0].events = POLLIN;
    this->_nbClients = 0;
    this->_index = 0;
    for (auto &client : _clientsList) {
        client = nullptr;
    }
    _commandFactory.registerCommand(PacketType::MOVE,
        [](Packet &p) -> std::unique_ptr<ServerCommand> { return std::make_unique<ServerCommandMove>(p); });
    _commandFactory.registerCommand(PacketType::SET_ID,
        [](Packet &p) -> std::unique_ptr<ServerCommand> { return std::make_unique<ServerCommandSetId>(p); });
    _commandFactory.registerCommand(PacketType::CONNECT_PLAYER,
        [](Packet &p) -> std::unique_ptr<ServerCommand> { return std::make_unique<ServerCommandConnectPlayer>(p); });
    loadMap(_mapPath);
    printMap();
}

Server::~Server() {}

void Server::loadMap(const std::string &mapPath) {
    std::ifstream mapFile(mapPath);
    if (!mapFile.is_open()) {
        throw std::runtime_error("Failed to load map");
        return;
    }
    std::string line;
    _mapWidth = 0;
    _mapHeight = 0;
    _mapBuffer.clear();
    for (size_t i = 0; std::getline(mapFile, line); i++) {
        for (size_t j = 0; j < line.size(); ++j) {
            switch (line[j]) {
                case COIN:
                    _map.emplace_back(line[j], i, j);
                    break;
                case ELECTRIC_TRAP:
                    _map.emplace_back(line[j], i, j);
                    break;
                default:
                    break;
            }
        }
        _mapWidth = line.size() + 1;
        _mapHeight++;
        _mapBuffer += line;
    }
    mapFile.close();
}

void Server::printMap() {
    for (const auto &tile : _map) {
        std::cout << "Tile: " << tile.getType() << " at (" << tile.getX() << ", " << tile.getY() << ")" << std::endl;
    }
    std::cout << _mapHeight << " " << _mapWidth << std::endl;
    std::cout << _mapBuffer << std::endl;
}

int Server::addClient(int clientFd) {
    if (_nbClients >= MAX_CLIENT) {
        std::cerr << "Error: Maximum number of clients reached." << std::endl;
        return 0;
    }

    for (int i = 0; i < MAX_CLIENT; ++i) {
        if (!_clientsList[i]) {
            _clientsList[i] = std::make_unique<ClientHandler>(clientFd, i);
            _fds[_nbClients + 1].fd = clientFd;
            _fds[_nbClients + 1].events = POLLIN;
            _nbClients++;
            std::cout << "Client added at index " << i << std::endl;
            return i;
        }
    }
    return 0;
}

void Server::removeClient(int index) {
    if (index < 0 || index >= MAX_CLIENT || !_clientsList[index]) {
        std::cerr << "Error: Invalid client index " << index << std::endl;
        return;
    }

    _clientsList[index]->disconnect();
    _clientsList[index].reset();

    for (int i = index + 1; i < _nbClients; ++i) {
        _fds[i] = _fds[i + 1];
    }
    _fds[_nbClients].fd = -1;
    _nbClients--;
    std::cout << "Client removed at index " << index << std::endl;
}

int Server::getServerSocket() const {
    return this->_socket.getSocketFd();
}

void Server::broadcastMessage(const std::string &message) {
    for (const auto &client : _clientsList) {
        if (client) {
            client->sendMessage(message);
        }
    }
}

void Server::broadcastMessageExlude(const std::string &message, int exclude) {
    for (int i = 0; i < MAX_CLIENT; ++i) {
        if (_clientsList[i] && i != exclude) {
            _clientsList[i]->sendMessage(message);
        }
    }
}

void Server::serverLoop() {
    int left = 0;
    auto start = std::chrono::high_resolution_clock::now();

    while (1) {
        // this->_gameState.update();
        this->handleConnections();
        auto now = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = now - start;
        if (elapsed.count() > 0.01) {
            start = now;
            std::unordered_map<int, std::shared_ptr<PlayerState>> &playerList = _gameState.getPlayerList();
            for (const auto &[player, playerState] : playerList) {
                if (_clientsList.at(player)) {
                    ServerCommandMove moveCommand(player, playerState->getPositionX(), playerState->getPositionY());
                    Packet packet = moveCommand.getPacket();
                    this->broadcastMessageExlude(packet.getStringData(), player);
                    packet.printBytes();
                }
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
    for (int i = 0; i <= MAX_CLIENT; ++i) {
        if (this->_fds[i].revents & POLLIN) {
            if (this->_fds[i].fd == this->_socket.getSocketFd()) {
                handleNewConnection();
            } else {
                handleClientMessage(i - 1);
            }
        }
    }
}

void Server::handleNewConnection() {
    socklen_t lenAddr = sizeof(this->_addr);
    int clientFd = accept(this->getServerSocket(), reinterpret_cast<struct sockaddr *>(&this->_addr), &lenAddr);

    if (clientFd < 0) {
        perror("accept");
        return;
    }

    int client_index = addClient(clientFd);
    if (client_index < 0) {
        close(clientFd);
        return;
    }
    ServerCommandSetId setIdCommand(client_index);
    Packet connectPacket = setIdCommand.getPacket();
    _clientsList[client_index]->sendMessage(connectPacket.getStringData());

    for (int i = 0; i < MAX_CLIENT; ++i) {
        if (i == client_index) {
            continue;
        }
        if (_clientsList[i]) {
            ServerCommandConnectPlayer connectPlayerCommand(i);
            Packet packet = connectPlayerCommand.getPacket();
            _clientsList[client_index]->sendMessage(packet.getStringData());
        }
    }
    ServerCommandConnectPlayer connectPlayerCommand(client_index);
    Packet packet = connectPlayerCommand.getPacket();
    this->broadcastMessage(packet.getStringData());

    this->_gameState.addPlayer(client_index);

    CommandMap mapCommand(_mapWidth, _mapHeight, _mapBuffer);
    Packet mapPacket = mapCommand.getPacket();
    _clientsList[client_index]->sendMessage(mapPacket.getStringData());
}

void Server::handleClientMessage(int i) {
    if (i < 0 || i >= MAX_CLIENT || !_clientsList[i]) {
        return;
    }

    char buffer[1024] = {0};
    ssize_t bytes = read(this->_fds[i + 1].fd, buffer, sizeof(buffer));

    if (bytes <= 0) {
        std::cout << "Client " << i << " disconnected." << std::endl;
        removeClient(i);
        _gameState.removePlayer(i);
        return;
    }

    Packet packet(buffer, bytes);
    std::unique_ptr<ServerCommand> command = _commandFactory.createCommand(packet);
    if (command) {
        command->apply(*this);
    } else {
        std::cerr << "Error: Unknown command type." << std::endl;
    }
}

GameState &Server::getGameState() {
    return this->_gameState;
}

