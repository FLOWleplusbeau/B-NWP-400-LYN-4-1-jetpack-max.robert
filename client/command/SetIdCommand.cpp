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
SetIdCommand::SetIdCommand(int id) : _id(id) {}

void SetIdCommand::apply(GameState &g) {
    g.setCurrentPlayer(this->_id);
    g.addPlayer(this->_id);
}

Packet SetIdCommand::getPacket() const {
    Packet packet;
    packet.writeInt(static_cast<int>(PacketType::SET_ID));
    packet.writeInt(sizeof(int) * 3);
    packet.writeInt(this->_id);
    return packet;
}