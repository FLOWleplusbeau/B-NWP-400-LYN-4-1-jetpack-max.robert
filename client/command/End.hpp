/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** End
*/

#ifndef END_HPP_
    #define END_HPP_

#include "ClientCommand.hpp"
#include "../../common/command/End.hpp"

class ClientCommandEnd : public ClientCommand, public CommandEnd {
    public:
        ClientCommandEnd(Packet &packet) : CommandEnd(packet) {};
        ClientCommandEnd(int id) : CommandEnd(id) {};
        void print(bool isSend) const override {CommandEnd::print(isSend);};
        void apply(GameState &g) override;
};

#endif /* !END_HPP_ */
