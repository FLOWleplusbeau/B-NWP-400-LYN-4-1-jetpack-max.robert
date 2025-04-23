/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** ConnectPlayerCommand
*/

#ifndef CONNECTPLAYERCOMMAND_HPP_
    #define CONNECTPLAYERCOMMAND_HPP_

#include "ClientCommand.hpp"
#include "../../common/command/ConnectPlayer.hpp"

class ClientCommandConnectPlayer : public CommandConnectPlayer, public ClientCommand {
    public:
        ClientCommandConnectPlayer(Packet &packet) : CommandConnectPlayer(packet) {};
        ClientCommandConnectPlayer(int id) : CommandConnectPlayer(id) {};
        void print(bool isSend) const override {CommandConnectPlayer::print(isSend);};
        void apply(GameState &g) override;
};

#endif /* !CONNECTPLAYERCOMMAND_HPP_ */
