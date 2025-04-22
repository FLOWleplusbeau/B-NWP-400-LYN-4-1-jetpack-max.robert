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
#include "../common/command/Start.hpp"
#include "../common/command/Coin.hpp"
#include "../common/command/Dead.hpp"
#include "../common/command/End.hpp"
#include "command/ConnectPlayer.hpp"
#include "command/Move.hpp"
#include "command/Ready.hpp"
#include "command/ServerCommand.hpp"
#include "command/SetId.hpp"
#include "../common/command/Map.hpp"
#include "command/Speed.hpp"
#include <chrono>
#include <iostream>
#include <fstream>
#include <memory>
#include <vector>

Server::Server(int port, std::string map, bool debug): _mapPath(map), _debug(debug),
    _timepoint(std::chrono::high_resolution_clock::now()) {
    this->_socket.bindPort(port);
    this->_socket.startListening(MAX_CLIENT);
    this->_nbClients = 0;
    for (auto &client : _clientsList) {
        client = nullptr;
    }
    _commandFactory.registerCommand(PacketType::MOVE,
        [](Packet &p) -> std::unique_ptr<ServerCommand> { return std::make_unique<ServerCommandMove>(p); });
    _commandFactory.registerCommand(PacketType::SET_ID,
        [](Packet &p) -> std::unique_ptr<ServerCommand> { return std::make_unique<ServerCommandSetId>(p); });
    _commandFactory.registerCommand(PacketType::CONNECT_PLAYER,
        [](Packet &p) -> std::unique_ptr<ServerCommand> { return std::make_unique<ServerCommandConnectPlayer>(p); });
    _commandFactory.registerCommand(PacketType::READY,
        [](Packet &p) -> std::unique_ptr<ServerCommand> { return std::make_unique<ServerCommandReady>(p); });
    _commandFactory.registerCommand(PacketType::SPEED,
        [](Packet &p) -> std::unique_ptr<ServerCommand> { return std::make_unique<ServerCommandSpeed>(p); });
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
                    _map.emplace_back(line[j], j, i);
                    break;
                case ELECTRIC_TRAP:
                    _map.emplace_back(line[j], j, i);
                    break;
                default:
                    break;
            }
        }
        _mapWidth = line.size();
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

    while (1) {
        this->handleConnections();
        this->_gameState.update();
        this->handleSendPackets();
    }
}

void Server::handleSendPackets() {
    auto now = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = now - _timepoint;
    if (elapsed.count() > 0.01) {
        _timepoint = now;
        switch (_gameState.getState()) {
            case GameState::LOBBY:
                this->handleSendPacketsLobby();
                break;
            case GameState::GAME:
                this->handleSendPacketsGame();
                break;
            case GameState::GAMEOVER:
                this->handleSendPacketsEnd();
                break;
        }
    }
}

void Server::handleSendPacketsLobby() {
    std::unordered_map<int, std::shared_ptr<PlayerState>> &playerList = _gameState.getPlayerList();
    size_t playerCount = playerList.size();
    bool allReady = true;

    for (const auto &[player, playerState] : playerList) {
        if (_clientsList.at(player)) {
            ServerCommandReady readyCommand(player, playerState->isReady());
            Packet packet = readyCommand.getPacket();
            this->broadcastMessageExlude(packet.getStringData(), player);
            if (playerState->isReady() == false)
                allReady = false;
            if (_debug)
                packet.printBytes();
        }
    }
    if (playerCount >= 2 && allReady) {
        _gameState.setState(GameState::GAME);
        CommandStart startGameCommand;
        Packet packet = startGameCommand.getPacket();
        this->broadcastMessage(packet.getStringData());
        if (_debug)
            packet.printBytes();
    }
}

void Server::handleSendPacketsGame() {
    std::unordered_map<int, std::shared_ptr<PlayerState>> &playerList = _gameState.getPlayerList();
    bool allDead = true;
    for (const auto &[player, playerState] : playerList) {
        if (_clientsList.at(player)) {
            ServerCommandMove moveCommand(player, playerState->getPositionX(), playerState->getPositionY());
            Packet packet = moveCommand.getPacket();
            this->broadcastMessageExlude(packet.getStringData(), player);
            ServerCommandSpeed speedCommand(player, playerState->getSpeed(),
                playerState->getState() == PlayerState::State::JETPACK ? 1 : 0);
            Packet speedPacket = speedCommand.getPacket();
            this->broadcastMessageExlude(speedPacket.getStringData(), player);

            if (_debug) {
                packet.printBytes();
                speedPacket.printBytes();
            }

            PlayerState::CollisionInfo collision = playerState->getCollision(_gameState.getOffset());
            switch (collision.type) {
                case COIN: {
                    std::cout << "Player " << player << " collected a coin!" << std::endl;
                    CommandCoin coinCommand(player, collision.x, collision.y);
                    Packet coinPacket = coinCommand.getPacket();

                    playerState->addCoin();
                    playerState->removeTile(collision.x, collision.y);
                    this->broadcastMessage(coinPacket.getStringData());
                    if (_debug)
                        coinPacket.printBytes();
                    break;
                }
                case ELECTRIC_TRAP: {
                    std::cout << "Player " << player << " hit an electric trap!" << std::endl;
                    PlayerState::State state = playerState->getState();
                    if (state == PlayerState::State::STUNED || state == PlayerState::State::DEAD) {
                        break;
                    }
                    playerState->setState(PlayerState::State::STUNED);
                    playerState->refreshDeathTime();
                    CommandDead deadCommand(player);
                    Packet deadPacket = deadCommand.getPacket();
                    this->broadcastMessage(deadPacket.getStringData());
                    if (_debug)
                        deadPacket.printBytes();
                    break;
                }
                default:
                    break;
            }
            if (playerState->getState() != PlayerState::State::DEAD) {
                allDead = false;
            }
        }
    }
    if (allDead) {
        std::cout << "All players are dead!" << std::endl;
        int winnerId = -1;
        getGameState().setState(GameState::GAMEOVER);
        getGameState().setWinnerId(winnerId);
        CommandEnd endCommand(winnerId);
        Packet endPacket = endCommand.getPacket();
        this->broadcastMessage(endPacket.getStringData());
        if (_debug)
            endPacket.printBytes();
    }
}

void Server::handleSendPacketsEnd() {
    // TODO: Implement this function
}

void Server::handleConnections() {
    if (_socket.isReadable()) {
        this->handleNewConnection();
    }
    for (int i = 0; i < _nbClients; ++i) {
        if (_clientsList[i] && _clientsList[i]->getSocket().isReadable()) {
            this->handleClientMessage(i);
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
    std::weak_ptr<PlayerState> player = _gameState.getPlayer(client_index);

    CommandMap mapCommand(_mapWidth, _mapHeight, _mapBuffer);
    Packet mapPacket = mapCommand.getPacket();
    _clientsList[client_index]->sendMessage(mapPacket.getStringData());
    if (player.expired()) {
        return;
    }
    player.lock()->setMap(_map);
}

void Server::handleClientMessage(int i) {
    std::string message = _clientsList[i]->getSocket().receive();
    if (message.size() <= 0) {
        _gameState.removePlayer(_clientsList[i]->getId());
        removeClient(i);
        return;
    }

    _clientsList[i]->getPacketArena().addData(message);
    if (_debug)
        std::cout << "Received " << message.size() << " bytes from client." << i << std::endl;
    std::vector<Packet> packets = _clientsList[i]->getPacketArena().getValidPacket();
    for (auto &packet : packets) {
        std::unique_ptr<ServerCommand> command = _commandFactory.createCommand(packet);
        if (command) {
            command->apply(*this);
        } else {
            std::cerr << "Error: Unknown command type." << std::endl;
        }
    }
}

GameState &Server::getGameState() {
    return this->_gameState;
}

