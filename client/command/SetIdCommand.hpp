/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** SetIdCommand
*/

#ifndef SETIDCOMMAND_HPP_
    #define SETIDCOMMAND_HPP_

#include "ClientCommand.hpp"
#include "../../common/command/CommandSetId.hpp"

class ClientCommandSetId : public ClientCommand, public CommandSetId {
    public:
        ClientCommandSetId(Packet &packet) : CommandSetId(packet) {};
        ClientCommandSetId(int id) : CommandSetId(id) {};
        // Packet getPacket() const override {return CommandSetId::getPacket();}
        void apply(GameState &g) override;
};

#endif /* !SETIDCOMMAND_HPP_ */
