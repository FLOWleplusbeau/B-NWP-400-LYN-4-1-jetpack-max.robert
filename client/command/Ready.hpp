/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Ready
*/

#ifndef READY_HPP_
    #define READY_HPP_

#include "ClientCommand.hpp"
#include "../../common/Packet.hpp"
#include "../../common/command/Ready.hpp"


class ClientCommandReady : public ClientCommand, public CommandReady {
    public:
        ClientCommandReady(Packet &packet) : CommandReady(packet) {};
        ClientCommandReady(int id, int ready) : CommandReady(id, ready) {};
        void print(bool isSend) const override {CommandReady::print(isSend);};
        void apply(GameState &g) override;
};

#endif /* !READY_HPP_ */
