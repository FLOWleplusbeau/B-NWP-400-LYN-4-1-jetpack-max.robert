/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Move
*/

#ifndef MOVE_HPP_
    #define MOVE_HPP_

#include "ServerCommand.hpp"
#include "../../common/command/Move.hpp"

class ServerCommandMove : public ServerCommand, public CommandMove {
    public:
        ServerCommandMove(Packet &packet) : CommandMove(packet) {};
        ServerCommandMove(int id, float x, float y) : CommandMove(id, x, y) {};
        void print(bool isSend) const override { CommandMove::print(isSend); };
        void apply(Server &s) override;
};

#endif /* !MOVE_HPP_ */
