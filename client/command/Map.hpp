/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** ClientCommandMap
*/

#ifndef CLIENTCOMMANDMAP_HPP_
    #define CLIENTCOMMANDMAP_HPP_

#include "ClientCommand.hpp"
#include "../../common/command/Map.hpp"

class ClientCommandMap : public CommandMap, public ClientCommand {
    public:
        ClientCommandMap(Packet &packet) : CommandMap(packet) {};
        ClientCommandMap(int width, int height, const std::string &mapContent) : CommandMap(width, height, mapContent) {};
        void print(bool isSend) const override {CommandMap::print(isSend);};
        void apply(GameState &g) override;
};

#endif /* !CLIENTCOMMANDMAP_HPP_ */