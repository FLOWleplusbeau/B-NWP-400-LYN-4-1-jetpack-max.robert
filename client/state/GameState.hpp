/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Game
*/

#ifndef GAME_HPP_
    #define GAME_HPP_

#include <unordered_map>
#include <memory>
#include "PlayerState.hpp"
#include <chrono>

class GameState {
    public:
        GameState();
        ~GameState();
        void update();
        int addPlayer(int id);
        void removePlayer(int id);
        std::shared_ptr<PlayerState> getPlayer(int id);
        std::unordered_map<int, std::shared_ptr<PlayerState>> &getPlayerList();
        int getCurrentPlayerId() const;
        void setCurrentPlayer(int id);
        float getDeltaTime() const;
    private:
        void handleEvents();
        std::unordered_map<int, std::shared_ptr<PlayerState>> _playerList;
        int _currentPlayerId;
        float _dt;
        std::chrono::time_point<std::chrono::high_resolution_clock> lastTime;
};

#endif /* !GAME_HPP_ */
