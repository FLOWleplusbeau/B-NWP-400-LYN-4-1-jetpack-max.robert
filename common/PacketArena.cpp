/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** PacketArena
*/

#include "PacketArena.hpp"
#include "Packet.hpp"
#include <string>
#include <iostream>

PacketArena::PacketArena() : buffer("") {}
PacketArena::~PacketArena() {}

void PacketArena::addData(std::string data) {
    this->buffer += data;
}
size_t PacketArena::getSize() const {
    return this->buffer.size();
}

std::vector<Packet> PacketArena::getValidPacket() {
    std::vector<Packet> packets;
    size_t offset = 0;

    while (offset + sizeof(int) * 2 <= this->buffer.size()) {
        Packet packet(this->buffer.substr(offset));
        int packetId = packet.readInt();
        int packetSize = packet.readInt();

        if (packetId >= static_cast<int>(PacketType::MAX)) {
            std::cerr << "Invalid packet detected" << packetId << std::endl;
            offset += sizeof(int) * 2;
            continue;
        }
        size_t totalPacketSize = sizeof(int) * 2 + packetSize;
        if (offset + totalPacketSize > this->buffer.size()) {
            std::cerr << "Incomplete packet detected. Waiting for more data." << std::endl;
            break;
        }
        std::string packetData = this->buffer.substr(offset, totalPacketSize);
        packets.push_back(Packet(packetData));
        offset += totalPacketSize;
    }
    this->buffer.erase(0, offset);
    return packets;
}