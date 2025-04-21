/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Packet
*/

#ifndef PACKET_HPP_
    #define PACKET_HPP_

#include <string>
#include <vector>

enum class PacketType {
    SET_ID = 1,
    CONNECT_PLAYER = 2,
    DISCONNECT_PLAYER = 3,
    READY = 4,
    START = 5,
    MOVE = 6,
    SPEED = 7,
    COLLECT_COIN = 8,
    MAP = 9,
    MAX = 10,
};

class Packet {
    public:
        Packet();
        Packet(const std::string &data);
        Packet(const char *data, size_t size);
        ~Packet();
        Packet &writeInt(int value);
        Packet &writeString(const std::string &str);
        Packet &writeFloat(float value);
        int readInt();
        std::string readString();
        float readFloat();
        std::string getStringData() const;
        const char *getData() const;
        size_t getSize() const;
        void printBytes();
    private:
        std::vector<char> buffer;
        size_t readOffset = 0;
};

#endif /* !PACKET_HPP_ */
