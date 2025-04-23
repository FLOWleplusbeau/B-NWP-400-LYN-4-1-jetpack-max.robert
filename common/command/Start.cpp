/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Start
*/

#include "Start.hpp"
#include <iostream>

CommandStart::CommandStart(Packet &packet) {}
CommandStart::CommandStart() {}

Packet CommandStart::getPacket() const {
    Packet packet;
    packet.writeInt(static_cast<int>(PacketType::START));
    packet.writeInt(0);
    return packet;
}

void CommandStart::print(bool isSend) const {
    if (isSend)
        std::cout << "SEND: ";
    else
        std::cout << "RECEIVE: ";
    std::cout << "START" << std::endl;
}