/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Dead
*/

#ifndef DEAD_HPP_
    #define DEAD_HPP_


#include "ClientCommand.hpp"
#include "../../common/command/Dead.hpp"

class ClientCommandDead : public CommandDead, public ClientCommand {
    public:
        ClientCommandDead(Packet &packet) : CommandDead(packet) {};
        ClientCommandDead(int id) : CommandDead(id) {};
        void print(bool isSend) const override {CommandDead::print(isSend);};
        void apply(GameState &g) override;
};

#endif /* !DEAD_HPP_ */
