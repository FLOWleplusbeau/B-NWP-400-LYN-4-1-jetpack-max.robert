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
        float getOffset() const;
    private:
        void handleEvents();
        float _dt;
        float _offset;
        std::chrono::time_point<std::chrono::high_resolution_clock> _timepoint;
        int _currentPlayerId;
        std::unordered_map<int, std::shared_ptr<PlayerState>> _playerList;
};

#endif /* !GAME_HPP_ */
