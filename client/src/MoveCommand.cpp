/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** MoveCommand
*/

#include "../include/MoveCommand.hpp"
#include "../../client/include/SFML.hpp"
#include "../../shared/include/CommandFactory.hpp"


MoveCommand::MoveCommand(Packet &packet) {
    this->_x = packet.readInt();
    this->_y = packet.readInt();
}

void MoveCommand::applyClient(SFML &a) {
    a.setCubePosition(_x, _y);
}

void MoveCommand::applyServer(Server &s)
{
    return;
}

REGISTER_COMMAND(PacketType::PlayerMove, MoveCommand)
