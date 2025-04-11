/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** SetIdCommand
*/

#include "SetIdCommand.hpp"

SetIdCommand::SetIdCommand(Packet &packet) {
    this->_id = packet.readInt();
}

void SetIdCommand::apply(GameState &g) {
    g.setCurrentPlayer(this->_id);
    g.addPlayer(this->_id);
}