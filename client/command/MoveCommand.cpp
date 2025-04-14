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

MoveCommand::MoveCommand(int x, int y) : _x(x), _y(y) {}

void MoveCommand::apply(GameState &g) {
    std::shared_ptr<PlayerState> player = g.getPlayer(g.getCurrentPlayerId());
    if (player) {
        player->setPosition(this->_x, this->_y);
    }
}

Packet MoveCommand::getPacket() const {
    Packet packet;
    packet.writeInt(static_cast<int>(PacketType::MOVE));
    packet.writeInt(sizeof(int) * 4);
    packet.writeInt(this->_x);
    packet.writeInt(this->_y);
    return packet;
}