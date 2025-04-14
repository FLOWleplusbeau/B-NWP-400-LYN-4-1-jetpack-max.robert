/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** packetArena
*/

#ifndef PACKETARENA_HPP_
    #define PACKETARENA_HPP_

#include <string>
#include <vector>
#include "Packet.hpp"

class PacketArena {
    public:
        PacketArena();
        ~PacketArena();

        void addData(std::string data);
        size_t getSize() const;
        std::vector<Packet> getValidPacket();
    private:
        std::string buffer;
};

#endif /* !PACKETARENA_HPP_ */
