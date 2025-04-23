/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Ready
*/

#ifndef READY_HPP_
    #define READY_HPP_

#include "ServerCommand.hpp"
#include "../../common/command/Ready.hpp"

class ServerCommandReady : public ServerCommand, public CommandReady {
    public:
        ServerCommandReady(Packet &packet) : CommandReady(packet) {};
        ServerCommandReady(int id, int ready) : CommandReady(id, ready) {};
        void print(bool isSend) const override { CommandReady::print(isSend); };
        void apply(Server &s) override;
};

#endif /* !READY_HPP_ */
