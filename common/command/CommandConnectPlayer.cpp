/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** CommandConnectPlayer.
*/

#include "CommandConnectPlayer.hpp"

CommandConnectPlayer::CommandConnectPlayer(Packet &packet) {
    _id = packet.readInt();
}
CommandConnectPlayer::CommandConnectPlayer(int id) : _id(id) {}


Packet CommandConnectPlayer::getPacket() const
{
    Packet packet;

    packet.writeInt(static_cast<int>(PacketType::CONNECT_PLAYER));
    packet.writeInt(sizeof(int) * 1);
    packet.writeInt(_id);
    return packet;
}