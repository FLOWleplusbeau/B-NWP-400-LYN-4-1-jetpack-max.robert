/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Start
*/

#ifndef START_HPP_
    #define START_HPP_


#include "ClientCommand.hpp"
#include "../../common/command/Start.hpp"

class ClientCommandStart : public ClientCommand, public CommandStart {
    public:
        ClientCommandStart(Packet &packet) : CommandStart(packet) {};
        ClientCommandStart() : CommandStart() {};
        void print(bool isSend) const override {CommandStart::print(isSend);};
        void apply(GameState &g) override;
};


#endif /* !START_HPP_ */
