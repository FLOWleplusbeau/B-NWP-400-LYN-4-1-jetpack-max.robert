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

class GameState {
    public:
        GameState();
        ~GameState();
        void update();
        int addPlayer(int id);
        void removePlayer(int id);
        std::shared_ptr<PlayerState> getPlayer(int id);
    private:
        void handleEvents();
        std::unordered_map<int, std::shared_ptr<PlayerState>> _playerList;
};

#endif /* !GAME_HPP_ */
