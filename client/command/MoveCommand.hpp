/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** MoveCommand
*/

#ifndef MOVECOMMAND_HPP_
    #define MOVECOMMAND_HPP_

#include "ClientCommand.hpp"
#include "../../common/command/CommandMove.hpp"

class ClientCommandMove : public ClientCommand, public CommandMove {
    public:
        ClientCommandMove(Packet &packet) : CommandMove(packet) {};
        ClientCommandMove(int id, float x, float y) : CommandMove(x, y) {};
        // Packet getPacket() const override {return CommandMove::getPacket();}
        void apply(GameState &g) override;
};


#endif /* !MOVECOMMAND_HPP_ */
