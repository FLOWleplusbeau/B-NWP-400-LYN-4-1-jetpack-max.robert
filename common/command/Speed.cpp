/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Speed
*/

#include "Speed.hpp"


CommandSpeed::CommandSpeed(Packet &packet) {
    _id = packet.readInt();
    _speed = packet.readFloat();
    _jumpacking = packet.readInt();
}
CommandSpeed::CommandSpeed(int id, float speed, int jumpacking)  : _id(id), _speed(speed), _jumpacking(jumpacking) {}

Packet CommandSpeed::getPacket() const {
    Packet packet;
    packet.writeInt(static_cast<int>(PacketType::SPEED));
    packet.writeInt(sizeof(int) * 2 + sizeof(float));
    packet.writeInt(_id);
    packet.writeFloat(_speed);
    packet.writeInt(_jumpacking);
    return packet;
}