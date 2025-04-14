/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** CommandSetId
*/

#include "CommandSetId.hpp"

CommandSetId::CommandSetId(Packet &packet) {
    this->_id = packet.readInt();
}
CommandSetId::CommandSetId(int id) : _id(id) {}

Packet CommandSetId::getPacket() const {
    Packet packet;
    packet.writeInt(static_cast<int>(PacketType::SET_ID));
    packet.writeInt(sizeof(int) * 3);
    packet.writeInt(this->_id);
    return packet;
}