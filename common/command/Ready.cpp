/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Ready
*/

#include "Ready.hpp"
#include <iostream>

CommandReady::CommandReady(Packet &packet) {
    _id = packet.readInt();
    _ready = packet.readInt();
}

CommandReady::CommandReady(int id, int ready) : _id(id), _ready(ready) {}

Packet CommandReady::getPacket() const {
    Packet packet;
    packet.writeInt(static_cast<int>(PacketType::READY));
    packet.writeInt(sizeof(int) * 2);
    packet.writeInt(_id);
    packet.writeInt(_ready);
    return packet;
}

void CommandReady::print(bool isSend) const {
    if (isSend)
        std::cout << "SEND: ";
    else
        std::cout << "RECEIVE: ";
    std::cout << "READY: id: " << _id << " ready: " << _ready << std::endl;
}