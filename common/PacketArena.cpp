/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** PacketArena
*/

#include "PacketArena.hpp"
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

    std::cout << "Buffer size: " << this->buffer.size() << std::endl;
    while (offset < this->buffer.size()) {
        if (this->buffer.size() < offset + sizeof(int) * 2) {
            break;
        }
        Packet packet(this->buffer);
        int packetId = packet.readInt();
        int packetSize = packet.readInt();

        std::cout << "Packet ID: " << packetId << ", Packet Size: " << packetSize << std::endl;
        if (packetSize == 0 || packetId < 0 || packetId >= 5) {
            break;
        }
        packetSize += sizeof(int) * 2;
        if (this->buffer.size() < offset + packetSize)
            break;
        std::string packetData = this->buffer.substr(offset, packetSize + offset);
        packets.push_back(Packet(packetData));
        offset += packetSize;
    }
    this->buffer.erase(0, offset);
    return packets;
}