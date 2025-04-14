/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** MoveCommand
*/

#include "MoveCommand.hpp"


void ClientCommandMove::apply(GameState &g) {
    std::shared_ptr<PlayerState> player = g.getPlayer(g.getCurrentPlayerId());
    if (player) {
        player->setPosition(this->_x, this->_y);
    }
}
