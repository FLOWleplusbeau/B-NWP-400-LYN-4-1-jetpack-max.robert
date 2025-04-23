/*
** EPITECH PROJECT, 2025
** bs
** File description:
** server
*/

#ifndef BS_SERVER_HPP
    #define BS_SERVER_HPP
    #include <array>
    #include <memory>
    #include <poll.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <vector>
    #include "../common/Socket.hpp"
    #include "ClientHandler.hpp"
    #include "../common/CommandFactory.hpp"
    #include "../common/PacketArena.hpp"
    #include "../common/state/GameState.hpp"
    #include "../common/Tile.hpp"
    #define MAX_CLIENT 5
    #define COMM_REFRESH_RATE 60

class ServerCommand;

class Server {
    public:
        Server(int port, std::string map, bool debug);
        ~Server();
        int addClient(int clientFd);
        void removeClient(int index);
        void serverLoop();
        int getServerSocket() const;
        int getMapWidth() const;
        void broadcastMessage(const std::string &message);
        void broadcastMessageExlude(const std::string &message, int exclude);
        GameState &getGameState();
    private:
        void handleConnections();
        void handleNewConnection();
        void handleClientMessage(int index);
        void handleSendPackets();
        void handleSendPacketsLobby();
        void handleSendPacketsGame();
        void handleSendPacketsEnd();
        void setupFactory();
        void loadMap(const std::string &mapPath);
        void printMap();
        void initializeNewClient(int client_index);
        void notifyExistingClients(int client_index);
        void notifyNewClient(int client_index);
        void sendMapToClient(int client_index);
        void processLobbyPlayer(int player, const std::shared_ptr<PlayerState> &playerState, bool &allReady);
        void startGame();
        void processGamePlayer(int player, const std::shared_ptr<PlayerState> &playerState, bool &allDead);
        void sendPlayerMovement(int player, const std::shared_ptr<PlayerState> &playerState);
        void sendPlayerSpeed(int player, const std::shared_ptr<PlayerState> &playerState);
        void handleCollision(int player, const std::shared_ptr<PlayerState> &playerState, const PlayerState::CollisionInfo &collision);
        void handleCoinCollision(int player, const std::shared_ptr<PlayerState> &playerState, const PlayerState::CollisionInfo &collision);
        void handleTrapCollision(int player, const std::shared_ptr<PlayerState> &playerState);
        void endGame();
        Socket                                                  _socket;
        struct sockaddr_in                                      _addr;
        std::array<std::unique_ptr<ClientHandler>, MAX_CLIENT>  _clientsList;
        int                                                     _nbClients;
        CommandFactory<ServerCommand>                           _commandFactory;
        PacketArena                                             _packetArena;
        GameState                                               _gameState;
        std::string                                             _mapPath;
        bool                                                    _debug;
        std::vector<Tile>                                       _map;
        int                                                     _mapWidth;
        int                                                     _mapHeight;
        std::string                                             _mapBuffer;
        std::chrono::time_point<std::chrono::high_resolution_clock> _timepoint;
};

#endif //BS_SERVER_HPP