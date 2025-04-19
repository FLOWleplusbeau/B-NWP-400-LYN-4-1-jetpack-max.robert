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
    _state(IDLE) {}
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
    _state = state;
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

State PlayerState::getState() const {
    return _state;
}

void PlayerState::move(int dx, int dy) {
    _x += dx;
    _y += dy;
}