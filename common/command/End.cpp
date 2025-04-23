/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** End
*/

#include "End.hpp"
#include <iostream>

CommandEnd::CommandEnd(Packet &packet) {
    _id = packet.readInt();
}
CommandEnd::CommandEnd(int id): _id(id) {}

Packet CommandEnd::getPacket() const {
    Packet packet;
    packet.writeInt(static_cast<int>(PacketType::END));
    packet.writeInt(sizeof(int));
    packet.writeInt(_id);
    return packet;
}

void CommandEnd::print(bool isSend) const {
    if (isSend)
        std::cout << "SEND: ";
    else
        std::cout << "RECEIVE: ";
    std::cout << "END: id: " << _id << std::endl;
}