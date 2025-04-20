/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** GameState
*/

#include "GameState.hpp"
#include "PlayerState.hpp"
#include <chrono>
#include <unordered_map>

GameState::GameState(): _dt(0), _timepoint(std::chrono::high_resolution_clock::now()), _currentPlayerId(-1) {}
GameState::~GameState() {}

void GameState::update() {
    auto currentTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<float> elapsedTime = currentTime - _timepoint;
    _dt = elapsedTime.count();
    _timepoint = currentTime;

    _offset += 200 * _dt;
    for (auto &player : _playerList) {
        player.second->update(_dt);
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
    _currentPlayerId = id;
}

int GameState::getCurrentPlayerId() const {
    return _currentPlayerId;
}

float GameState::getDeltaTime() const {
    return _dt;
}

float GameState::getOffset() const {
    return _offset;
}