/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** ServerCommandMap
*/

#ifndef SERVERCOMMANDMAP_HPP_
    #define SERVERCOMMANDMAP_HPP_

#include "ServerCommand.hpp"
#include "../../common/command/Map.hpp"

class ServerCommandMap : public ServerCommand, public CommandMap {
    public:
        ServerCommandMap(Packet &packet) : CommandMap(packet) {};
        ServerCommandMap(int width, int height, const std::string &mapContent) : CommandMap(width, height, mapContent) {};
        void print(bool isSend) const override { CommandMap::print(isSend); };
        void apply(Server &s) override;
};

#endif /* !SERVERCOMMANDMAP_HPP_ */