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

GameState::GameState(): _dt(0), _timepoint(std::chrono::high_resolution_clock::now()), _currentPlayerId(-1),
    _state(LOBBY) {}
GameState::~GameState() {}

void GameState::update() {
    updateDeltaTime();

    switch (_state) {
        case GAME:
            updateGame();
            break;
        case LOBBY:
            updateLobby();
            break;
        case GAMEOVER:
            updateGameOver();
            break;
    }
}

void GameState::updateDeltaTime() {
    auto currentTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<float> elapsedTime = currentTime - _timepoint;
    _dt = elapsedTime.count();
    _timepoint = currentTime;
}

void GameState::updateGame() {
    _offset += 200 * _dt;
    for (auto &player : _playerList) {
        player.second->update(_dt);
    }
}

void GameState::updateLobby() {
    return;
}

void GameState::updateGameOver() {
    return;
}

int GameState::addPlayer(int id) {
    _playerList[id] = std::make_shared<PlayerState>(id, 100, 600);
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

int GameState::getWinnerId() const {
    return _winnerId;
}
void GameState::setWinnerId(int id) {
    _winnerId = id;
}

int GameState::findWinnerId() {
    int winnerId = 0;
    int biggestCoins = 0;
    std::chrono::time_point<std::chrono::high_resolution_clock> latestTime;
    bool allDead = true;
    for (const auto &player : _playerList) {
        if (player.second->getState() != PlayerState::DEAD) {
            if (player.second->getCoins() > biggestCoins) {
                biggestCoins = player.second->getCoins();
                winnerId = player.first;
            }
        }
    }
    setWinnerId(winnerId);
    return winnerId;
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

void GameState::setState(State state) {
    switch (state) {
        case GAME:
            _state = GAME;
            _offset = 0;
            break;
        default:
            _state = state;
            break;
    }
}

GameState::State GameState::getState() const {
    return _state;
}