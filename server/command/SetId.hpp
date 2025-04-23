/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** SetId
*/

#ifndef SETID_HPP_
    #define SETID_HPP_

#include "ServerCommand.hpp"
#include "../../common/command/SetId.hpp"

class ServerCommandSetId : public ServerCommand, public CommandSetId {
    public:
        ServerCommandSetId(Packet &packet) : CommandSetId(packet) {};
        ServerCommandSetId(int id) : CommandSetId(id) {};
        void print(bool isSend) const override { CommandSetId::print(isSend); };
        void apply(Server &s) override;
};

#endif /* !SETID_HPP_ */
