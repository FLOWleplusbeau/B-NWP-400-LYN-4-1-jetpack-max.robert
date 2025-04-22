/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Dead
*/

#include "Dead.hpp"

CommandDead::CommandDead(Packet &packet) {
    this->_id = packet.readInt();
}
CommandDead::CommandDead(int id) : _id(id) {}

Packet CommandDead::getPacket() const {
    Packet packet;
    packet.writeInt(static_cast<int>(PacketType::DEAD));
    packet.writeInt(sizeof(int));
    packet.writeInt(this->_id);
    return packet;
}