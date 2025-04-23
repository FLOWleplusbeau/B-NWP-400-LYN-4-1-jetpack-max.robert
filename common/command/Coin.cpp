/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Coin
*/


#include "Coin.hpp"
#include <iostream>

CommandCoin::CommandCoin(Packet &packet)
{
    _id = packet.readInt();
    _x = packet.readInt();
    _y = packet.readInt();
}
CommandCoin::CommandCoin(int id, int x, int y) : _id(id), _x(x), _y(y) {}

Packet CommandCoin::getPacket() const
{
    Packet packet;
    packet.writeInt(static_cast<int>(PacketType::COLLECT_COIN));
    packet.writeInt(sizeof(int) * 3);
    packet.writeInt(_id);
    packet.writeInt(_x);
    packet.writeInt(_y);
    return packet;
}

void CommandCoin::print(bool isSend) const
{
    if (isSend)
        std::cout << "SEND: ";
    else
        std::cout << "RECEIVE: ";
    std::cout << "COIN: id: " << _id << " x: " << _x << " y: " << _y << std::endl;
}