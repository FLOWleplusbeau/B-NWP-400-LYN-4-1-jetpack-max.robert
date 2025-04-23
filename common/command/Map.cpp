/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** CommandMap
*/

#include "Map.hpp"
#include <iostream>
#include <cstring>

CommandMap::CommandMap(Packet &packet) {
    _width = packet.readInt();
    _height = packet.readInt();
    _mapContent = packet.readString();
}

CommandMap::CommandMap(int width, int height, const std::string &mapContent)
    : _width(width), _height(height), _mapContent(mapContent) {}

int CommandMap::getWidth() const {
    return this->_width;
}

int CommandMap::getHeight() const {
    return this->_height;
}

const std::string &CommandMap::getMapContent() const {
    return this->_mapContent;
}

void CommandMap::setWidth(int width) {
    this->_width = width;
}

void CommandMap::setHeight(int height) {
    this->_height = height;
}

void CommandMap::setMapContent(const std::string &mapContent) {
    this->_mapContent = mapContent;
}

Packet CommandMap::getPacket() const {
    Packet packet;

    packet.writeInt(static_cast<int>(PacketType::MAP));
    int payloadSize = sizeof(int) * 3 + _mapContent.size();
    packet.writeInt(payloadSize);
    packet.writeInt(_width);
    packet.writeInt(_height);
    packet.writeString(_mapContent);

    return packet;
}

void CommandMap::print(bool isSend) const {
    if (isSend)
        std::cout << "SEND: ";
    else
        std::cout << "RECEIVE: ";
    std::cout << "MAP: width: " << _width << " height: " << _height
              << " content: " << _mapContent << std::endl;
}