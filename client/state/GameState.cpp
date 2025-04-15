/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** GameState
*/

#include "GameState.hpp"
#include "PlayerState.hpp"
#include <unordered_map>

GameState::GameState() {}
GameState::~GameState() {}

void GameState::update(float deltaTime) {
    for (auto &player : _playerList) {
        player.second->update(deltaTime);
    }
}

int GameState::addPlayer(int id) {
    _playerList[id] = std::make_shared<PlayerState>(id, 0, 0);
    return id;
}

void GameState::removePlayer(int id) {
    _playerList.erase(id);
}

std::shared_ptr<PlayerState> GameState::getPlayer(int id) {
    auto it = _playerList.find(id);
    if (it != _playerList.end()) {
        return it->second;
    }
    return nullptr;
}

std::unordered_map<int, std::shared_ptr<PlayerState>> &GameState::getPlayerList() {
    return _playerList;
}

void GameState::setCurrentPlayer(int id) {
    _current_player_id = id;
}

int GameState::getCurrentPlayerId() const {
    return _current_player_id;
}