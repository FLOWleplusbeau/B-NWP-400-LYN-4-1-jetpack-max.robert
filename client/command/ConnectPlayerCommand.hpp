/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** ConnectPlayerCommand
*/

#ifndef CONNECTPLAYERCOMMAND_HPP_
    #define CONNECTPLAYERCOMMAND_HPP_

#include "ClientCommand.hpp"
#include "../../common/command/CommandConnectPlayer.hpp"

class ClientCommandConnectPlayer : public CommandConnectPlayer, public ClientCommand {
    public:
        ClientCommandConnectPlayer(Packet &packet) : CommandConnectPlayer(packet) {};
        ClientCommandConnectPlayer(int id) : CommandConnectPlayer(id) {};
        // Packet getPacket() const override {return CommandConnectPlayer::getPacket();}
        void apply(GameState &g) override;
};

#endif /* !CONNECTPLAYERCOMMAND_HPP_ */
