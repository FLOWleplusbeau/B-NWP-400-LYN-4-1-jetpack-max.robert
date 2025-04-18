/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Tile
*/

#include "Tile.hpp"

Tile::Tile(char type, int x, int y) : _type(type), _x(x), _y(y) {}
Tile::~Tile() {}

char Tile::getType() const {
    return _type;
}

int Tile::getX() const {
    return _x;
}

int Tile::getY() const {
    return _y;
}