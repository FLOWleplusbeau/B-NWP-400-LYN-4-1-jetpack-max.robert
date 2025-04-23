/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Command
*/

#ifndef COMMAND_HPP_
#define COMMAND_HPP_

#include "../Packet.hpp"

class Command {
    public:
        virtual ~Command() = default;
        virtual Packet getPacket() const = 0;
        virtual void print(bool isSend) const = 0;
};

#endif /* !COMMAND_HPP_ */
