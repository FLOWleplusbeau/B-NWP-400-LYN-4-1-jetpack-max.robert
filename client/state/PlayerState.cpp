/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** PlayerState
*/

#include "PlayerState.hpp"
PlayerState::PlayerState(int id, int x, int y) : _id(id), _x(x), _y(y), _height(40), _width(20), _speed(10) {}
PlayerState::~PlayerState() {}

void PlayerState::update() {
    // Update player state logic here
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

void PlayerState::move(int dx, int dy) {
    _x += dx;
    _y += dy;
}