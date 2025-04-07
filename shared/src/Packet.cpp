/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Packet
*/

#include "../include/Packet.hpp"
#include <cstring>

Packet::Packet() {}
Packet::~Packet() {}

Packet &Packet::writeInt(int value) {
    char data[sizeof(int)];
    std::memcpy(data, &value, sizeof(int));
    buffer.insert(buffer.end(), data, data + sizeof(int));
    return *this;
}

Packet &Packet::writeString(const std::string   &str) {
    this->writeInt(str.size());
    buffer.insert(buffer.end(), str.begin(), str.end());
    return *this;
}

const char *Packet::getData() const {
    return buffer.data();
}

size_t Packet::getSize() const {
    return buffer.size();
}


PacketReader::PacketReader(const char* d) : data(d) {}
PacketReader::~PacketReader() {}

int PacketReader::readInt() {
    int value;

    std::memcpy(&value, data + offset, sizeof(int));
    offset += sizeof(int);
    return value;
}

std::string PacketReader::readString() {
    int len = this->readInt();
    
    std::string str(data + offset, len);
    offset += len;
    return str;
}
