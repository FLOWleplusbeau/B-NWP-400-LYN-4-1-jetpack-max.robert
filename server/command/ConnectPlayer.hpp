/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** ConnectPlayer
*/

#ifndef CONNECTPLAYER_HPP_
    #define CONNECTPLAYER_HPP_

#include "ServerCommand.hpp"
#include "../../common/command/ConnectPlayer.hpp"

class ServerCommandConnectPlayer : public ServerCommand, public CommandConnectPlayer {
    public:
        ServerCommandConnectPlayer(Packet &packet) : CommandConnectPlayer(packet) {};
        ServerCommandConnectPlayer(int id) : CommandConnectPlayer(id) {};
        void apply(Server &s) override;
        void print(bool isSend) const override { CommandConnectPlayer::print(isSend); };
};


#endif /* !CONNECTPLAYER_HPP_ */
