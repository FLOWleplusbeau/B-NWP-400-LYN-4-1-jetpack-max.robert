/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Move
*/

#include "Move.hpp"
#include "../Server.hpp"
#include <iostream>

void ServerCommandMove::apply(Server &s) {
    s.getGameState().getPlayer(_id)->setPosition(_x, _y);
    std::cout << "Player " << _id << " moved to (" << _x << ", " << _y << ")" << std::endl;
}