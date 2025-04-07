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

class Packet {
    public:
        Packet();
        ~Packet();
        Packet &writeInt(int value);
        Packet &writeString(const std::string &str);
        const char *getData() const;
        size_t getSize() const;
    private:
        std::vector<char> buffer;
};

class PacketReader {
    public:
        PacketReader(const char* d);
        ~PacketReader();
        int readInt();
        std::string readString();
    private:
        const char *data;
        size_t offset = 0;
};

#endif /* !PACKET_HPP_ */
