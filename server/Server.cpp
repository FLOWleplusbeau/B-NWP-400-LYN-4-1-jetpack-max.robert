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
    setupFactory();
    std::cout << "Server started on port " << port << std::endl;
    loadMap(_mapPath);
    if (_debug)
        printMap();
}

Server::~Server() {}

void Server::setupFactory() {
    _commandFactory.registerCommand(PacketType::MOVE,
        [](Packet &p) -> std::unique_ptr<ServerCommand>
        { return std::make_unique<ServerCommandMove>(p); });
    _commandFactory.registerCommand(PacketType::SET_ID,
        [](Packet &p) -> std::unique_ptr<ServerCommand>
        { return std::make_unique<ServerCommandSetId>(p); });
    _commandFactory.registerCommand(PacketType::CONNECT_PLAYER,
        [](Packet &p) -> std::unique_ptr<ServerCommand>
        { return std::make_unique<ServerCommandConnectPlayer>(p); });
    _commandFactory.registerCommand(PacketType::READY,
        [](Packet &p) -> std::unique_ptr<ServerCommand>
        { return std::make_unique<ServerCommandReady>(p); });
    _commandFactory.registerCommand(PacketType::SPEED,
        [](Packet &p) -> std::unique_ptr<ServerCommand>
        { return std::make_unique<ServerCommandSpeed>(p); });
}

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
        auto now = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = now - _timepoint;
        if (elapsed.count() > 1.0/COMM_REFRESH_RATE) {
            _timepoint = now;
            this->handleConnections();
            this->_gameState.update();
            this->handleSendPackets();
        }
    }
}

void Server::handleSendPackets() {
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

void Server::handleSendPacketsLobby() {
    auto &playerList = _gameState.getPlayerList();
    size_t playerCount = playerList.size();
    bool allReady = true;

    for (const auto &[player, playerState] : playerList) {
        if (_clientsList.at(player)) {
            processLobbyPlayer(player, playerState, allReady);
        }
    }

    if (playerCount >= 2 && allReady) {
        startGame();
    }
}

void Server::processLobbyPlayer(int player, const std::shared_ptr<PlayerState> &playerState, bool &allReady) {
    ServerCommandReady readyCommand(player, playerState->isReady());
    Packet packet = readyCommand.getPacket();
    this->broadcastMessageExlude(packet.getStringData(), player);

    if (!playerState->isReady()) {
        allReady = false;
    }

    if (_debug) {
        readyCommand.print(true);
    }
}

void Server::startGame() {
    _gameState.setState(GameState::GAME);
    CommandStart startGameCommand;
    Packet packet = startGameCommand.getPacket();
    this->broadcastMessage(packet.getStringData());

    if (_debug) {
        startGameCommand.print(true);
    }
}

void Server::handleSendPacketsGame() {
    auto &playerList = _gameState.getPlayerList();
    bool allDead = true;

    for (const auto &[player, playerState] : playerList) {
        if (_clientsList.at(player)) {
            processGamePlayer(player, playerState, allDead);
        }
    }

    if (allDead || getGameState().getOffset() > getMapWidth() * TILE_SIZE) {
        endGame();
    }
}

void Server::processGamePlayer(int player, const std::shared_ptr<PlayerState> &playerState, bool &allDead) {
    sendPlayerMovement(player, playerState);
    sendPlayerSpeed(player, playerState);

    PlayerState::CollisionInfo collision = playerState->getCollision(_gameState.getOffset());
    handleCollision(player, playerState, collision);

    if (playerState->getState() != PlayerState::State::DEAD) {
        allDead = false;
    }
}

void Server::sendPlayerMovement(int player, const std::shared_ptr<PlayerState> &playerState) {
    ServerCommandMove moveCommand(player, playerState->getPositionX(), playerState->getPositionY());
    Packet packet = moveCommand.getPacket();
    this->broadcastMessageExlude(packet.getStringData(), player);

    if (_debug) {
        moveCommand.print(true);
    }
}

void Server::sendPlayerSpeed(int player, const std::shared_ptr<PlayerState> &playerState) {
    ServerCommandSpeed speedCommand(player, playerState->getSpeed(),
        playerState->getState() == PlayerState::State::JETPACK ? 1 : 0);
    Packet speedPacket = speedCommand.getPacket();
    this->broadcastMessageExlude(speedPacket.getStringData(), player);

    if (_debug) {
        speedCommand.print(true);
    }
}

void Server::handleCollision(int player, const std::shared_ptr<PlayerState> &playerState, const PlayerState::CollisionInfo &collision) {
    switch (collision.type) {
        case COIN:
            handleCoinCollision(player, playerState, collision);
            break;
        case ELECTRIC_TRAP:
            handleTrapCollision(player, playerState);
            break;
        default:
            break;
    }
}

void Server::handleCoinCollision(int player, const std::shared_ptr<PlayerState> &playerState, const PlayerState::CollisionInfo &collision) {
    CommandCoin coinCommand(player, collision.x, collision.y);
    Packet coinPacket = coinCommand.getPacket();

    playerState->addCoin();
    playerState->removeTile(collision.x, collision.y);
    this->broadcastMessage(coinPacket.getStringData());

    if (_debug) {
        coinCommand.print(true);
    }
}

void Server::handleTrapCollision(int player, const std::shared_ptr<PlayerState> &playerState) {
    if (playerState->getState() == PlayerState::State::STUNED || playerState->getState() == PlayerState::State::DEAD) {
        return;
    }

    playerState->setState(PlayerState::State::STUNED);
    CommandDead deadCommand(player);
    Packet deadPacket = deadCommand.getPacket();
    this->broadcastMessage(deadPacket.getStringData());

    if (_debug) {
        deadCommand.print(true);
    }
}

void Server::endGame() {
    int winnerId = _gameState.findWinnerId();
    _gameState.setState(GameState::GAMEOVER);
    _gameState.setWinnerId(winnerId);

    CommandEnd endCommand(winnerId);
    Packet endPacket = endCommand.getPacket();
    this->broadcastMessage(endPacket.getStringData());

    if (_debug) {
        endCommand.print(true);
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

    initializeNewClient(client_index);
    notifyExistingClients(client_index);
    notifyNewClient(client_index);

    this->_gameState.addPlayer(client_index);
    std::weak_ptr<PlayerState> player = _gameState.getPlayer(client_index);

    sendMapToClient(client_index);
    if (!player.expired()) {
        player.lock()->setMap(_map);
    }
}

void Server::initializeNewClient(int client_index) {
    ServerCommandSetId setIdCommand(client_index);
    Packet connectPacket = setIdCommand.getPacket();
    _clientsList[client_index]->sendMessage(connectPacket.getStringData());

    if (_debug) {
        setIdCommand.print(true);
    }
}

void Server::notifyExistingClients(int client_index) {
    for (int i = 0; i < MAX_CLIENT; ++i) {
        if (i == client_index || !_clientsList[i]) {
            continue;
        }
        ServerCommandConnectPlayer connectPlayerCommand(i);
        Packet packet = connectPlayerCommand.getPacket();
        _clientsList[client_index]->sendMessage(packet.getStringData());

        if (_debug) {
            connectPlayerCommand.print(true);
        }
    }
}

void Server::notifyNewClient(int client_index) {
    ServerCommandConnectPlayer connectPlayerCommand(client_index);
    Packet packet = connectPlayerCommand.getPacket();
    this->broadcastMessage(packet.getStringData());

    if (_debug) {
        connectPlayerCommand.print(true);
    }
}

void Server::sendMapToClient(int client_index) {
    CommandMap mapCommand(_mapWidth, _mapHeight, _mapBuffer);
    Packet mapPacket = mapCommand.getPacket();
    _clientsList[client_index]->sendMessage(mapPacket.getStringData());

    if (_debug) {
        mapCommand.print(true);
    }
}

void Server::handleClientMessage(int i) {
    std::string message = _clientsList[i]->getSocket().receive();
    if (message.size() <= 0) {
        _gameState.removePlayer(_clientsList[i]->getId());
        removeClient(i);
        return;
    }

    _clientsList[i]->getPacketArena().addData(message);
    std::vector<Packet> packets = _clientsList[i]->getPacketArena().getValidPacket();
    for (auto &packet : packets) {
        std::unique_ptr<ServerCommand> command = _commandFactory.createCommand(packet);
        if (command) {
            command->apply(*this);
            if (_debug) {
                command->print(false);
            }
        } else {
            std::cerr << "Error: Unknown command type." << std::endl;
        }
    }
}

GameState &Server::getGameState() {
    return this->_gameState;
}

int Server::getMapWidth() const {
    return _mapWidth;
}