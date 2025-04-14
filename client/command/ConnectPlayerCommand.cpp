/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** ConnectPlayerCommand
*/

#include "ConnectPlayerCommand.hpp"

ConnectPlayerCommand::ConnectPlayerCommand(Packet &packet)
{
    _id = packet.readInt();
}

ConnectPlayerCommand::ConnectPlayerCommand(int id) : _id(id)
{
}


void ConnectPlayerCommand::apply(GameState &g)
{
    g.addPlayer(_id);
}

Packet ConnectPlayerCommand::getPacket() const
{
    Packet packet;
    packet.writeInt(static_cast<int>(PacketType::CONNECT_PLAYER));
    packet.writeInt(sizeof(int) * 3);
    packet.writeInt(_id);
    return packet;
}