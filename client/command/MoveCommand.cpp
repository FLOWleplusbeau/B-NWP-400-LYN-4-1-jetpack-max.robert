/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** MoveCommand
*/

#include "MoveCommand.hpp"


MoveCommand::MoveCommand(Packet &packet) {
    this->_x = packet.readInt();
    this->_y = packet.readInt();
}

void MoveCommand::apply(GameState &g) {
    std::shared_ptr<PlayerState> player = g.getPlayer(g.getCurrentPlayerId());
    if (player) {
        player->setPosition(this->_x, this->_y);
    }
}