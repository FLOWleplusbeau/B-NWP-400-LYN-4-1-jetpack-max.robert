/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Packet
*/

#include "Packet.hpp"
#include <cstring>
#include <iostream>
#include <iomanip>

Packet::Packet() {}
Packet::Packet(const std::string &data): buffer(data.begin(), data.end()) {}
Packet::Packet(const char *data, size_t size): buffer(data, data + size) {}

Packet::~Packet() {}

Packet &Packet::writeInt(int value) {
    char data[sizeof(int)];
    std::memcpy(data, &value, sizeof(int));
    this->buffer.insert(this->buffer.end(), data, data + sizeof(int));
    return *this;
}

Packet &Packet::writeString(const std::string   &str) {
    this->writeInt(str.size());
    this->buffer.insert(this->buffer.end(), str.begin(), str.end());
    return *this;
}

Packet &Packet::writeFloat(float value) {
    char data[sizeof(float)];
    std::memcpy(data, &value, sizeof(float));
    this->buffer.insert(this->buffer.end(), data, data + sizeof(float));
    return *this;
}

std::string Packet::getStringData() const {
    return std::string(this->buffer.data(), this->buffer.size());
}

const char *Packet::getData() const {
    return this->buffer.data();
}

size_t Packet::getSize() const {
    return this->buffer.size();
}

int Packet::readInt() {
    int value;

    std::memcpy(&value, this->buffer.data() + readOffset, sizeof(int));
    this->readOffset += sizeof(int);
    return value;
}

std::string Packet::readString() {
    int len = this->readInt();
    
    std::string str(this->buffer.data() + readOffset, len);
    readOffset += len;
    return str;
}

float Packet::readFloat() {
    float value;

    std::memcpy(&value, this->buffer.data() + readOffset, sizeof(float));
    this->readOffset += sizeof(float);
    return value;
}

void Packet::printBytes() {
    std::cout << "Bytes: [ ";
    for (char byte : this->buffer) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(byte) << " ";
    }
    std::cout << std::dec << "] (Size: " << this->buffer.size() << ")" << std::endl;
}