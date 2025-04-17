/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** ClientCommandMap
*/

#ifndef CLIENTCOMMANDMAP_HPP_
    #define CLIENTCOMMANDMAP_HPP_

#include "ClientCommand.hpp"
#include "../../common/command/CommandMap.hpp"

class ClientCommandMap : public CommandMap, public ClientCommand {
    public:
        ClientCommandMap(Packet &packet) : CommandMap(packet) {};
        ClientCommandMap(int width, int height, const std::string &mapContent) : CommandMap(width, height, mapContent) {};
        void apply(GameState &g) override;
};

#endif /* !CLIENTCOMMANDMAP_HPP_ */