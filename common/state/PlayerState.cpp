/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** PlayerState
*/

#include "PlayerState.hpp"
#include <cstdio>

PlayerState::PlayerState(int id, int x, int y) : _id(id), _x(x), _y(y),
    _height(P_HEIGHT * P_SCALE), _width(P_WIDTH * P_SCALE), _speed(0),
    _nbCoins(0), _state(RUN) {}
PlayerState::~PlayerState() {}

void PlayerState::update(float deltaTime) {

    if (_state == JETPACK) {
        _speed -= P_JUMPFORCE * deltaTime;
    }
    _speed += P_GRAVITY * deltaTime;
    if (_speed > P_MAXSPEED)
        _speed = P_MAXSPEED;
    if (_speed < -P_MAXSPEED)
        _speed = -P_MAXSPEED;
    _y += _speed * deltaTime;
    if (_y > 600 - _height){
        _y = 600 - _height;
        _speed = 0;
    }
    if (_y < 0){
        _y = 0;
        _speed = 0;
    }

    if (_state == STUNED) {
        auto now = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::seconds>(now - _deathTime).count();
        if (duration > 1) {
            _state = DEAD;
        }
    }
}

int PlayerState::getId() const {
    return _id;
}
void PlayerState::setId(int id) {
    _id = id;
}
void PlayerState::setPosition(int x, int y) {
    _x = x;
    _y = y;
}

void PlayerState::addSpeed(float speed, float deltaTime) {
    _speed += -speed * deltaTime;
}

void PlayerState::setSpeed(float speed) {
    _speed = speed;
}

void PlayerState::setMap(const std::vector<Tile> &map) {
    _map = map;
}

void PlayerState::setJetpacking(bool jetpacking) {
    if (_state == DEAD || _state == STUNED)
        return;
    if (jetpacking) {
        _state = JETPACK;
    } else {
        _state = RUN;
    }
}

void PlayerState::setState(State state) {
    switch (state) {
        case STUNED:
            _state = state;
            refreshDeathTime();
            break;
        default:
            _state = state;
            break;
    }
    _state = state;
}

void PlayerState::setReady(bool ready) {
    _ready = ready;
}

const std::vector<Tile> &PlayerState::getMap() const {
    return _map;
}

int PlayerState::getPositionX() const {
    return _x;
}

int PlayerState::getPositionY() const {
    return _y;
}

int PlayerState::getSpeed() const {
    return _speed;
}

int PlayerState::getWidth() const {
    return _width;
}

int PlayerState::getHeight() const {
    return _height;
}

int PlayerState::getCoins() const {
    return _nbCoins;
}

PlayerState::State PlayerState::getState() const {
    return _state;
}

bool PlayerState::isReady() const {
    return _ready;
}

void PlayerState::move(int dx, int dy) {
    _x += dx;
    _y += dy;
}

void PlayerState::addCoin() {
    _nbCoins++;
}

void PlayerState::removeTile(int x, int y) {
    for (auto it = _map.begin(); it != _map.end(); ++it) {
        if (it->getX() == x && it->getY() == y) {
            _map.erase(it);
            return;
        }
    }
}

PlayerState::CollisionInfo PlayerState::getCollision(int xOffset) const {
    CollisionInfo info = { -1, -1, 0 };

    for (const auto &tile : _map) {
        float tx = tile.getX() * TILE_SIZE - xOffset;
        float ty = tile.getY() * TILE_SIZE;
        float tileRight = tx + TILE_SIZE;
        float tileBottom = ty + TILE_SIZE;
        if (_x < tileRight && _x + _width > tx &&
            _y < tileBottom && _y + _height > ty) {
            info.x = tile.getX();
            info.y = tile.getY();
            info.type = tile.getType();
            break;
        }
    }

    return info;
}

void PlayerState::refreshDeathTime() {
    _deathTime = std::chrono::high_resolution_clock::now();
}