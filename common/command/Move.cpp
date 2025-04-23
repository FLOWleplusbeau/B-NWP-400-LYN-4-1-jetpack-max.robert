/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** CommandMove
*/

#include "Move.hpp"
#include <iostream>

CommandMove::CommandMove(Packet &packet) {
    this->_id = packet.readInt();
    this->_x = packet.readInt();
    this->_y = packet.readInt();
}

CommandMove::CommandMove(int id, int x, int y) : _id(id), _x(x), _y(y) {}


Packet CommandMove::getPacket() const {
    Packet packet;
    packet.writeInt(static_cast<int>(PacketType::MOVE));
    packet.writeInt(sizeof(int) * 3);
    packet.writeInt(this->_id);
    packet.writeInt(this->_x);
    packet.writeInt(this->_y);
    return packet;
}

void CommandMove::print(bool isSend) const {
    if (isSend)
        std::cout << "SEND: ";
    else
        std::cout << "RECEIVE: ";
    std::cout << "MOVE: id: " << this->_id << " x: " << this->_x << " y: " << this->_y << std::endl;
}