/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** CommandFactory
*/

#ifndef COMMANDFACTORY_HPP_
    #define COMMANDFACTORY_HPP_

#include "Packet.hpp"
#include <iostream>
#include <memory>
#include <unordered_map>
#include <functional>

template <typename T>
class CommandFactory {
    public:
        CommandFactory() {};
        ~CommandFactory() {};

        void registerCommand(PacketType type, std::function<std::unique_ptr<T>(Packet &)> buildFunction)
        {
            commandMap[type] = buildFunction;
        };
        std::unique_ptr<T> createCommand(Packet &packet)
        {
            PacketType type = static_cast<PacketType>(packet.readInt());
            int size = packet.readInt();
            auto it = commandMap.find(type);
            if (it != commandMap.end()) {
                return it->second(packet);
            }
            return nullptr;
        };

    private:
        std::unordered_map<PacketType, std::function<std::unique_ptr<T>(Packet &)>> commandMap;
};;

#endif /* !COMMANDFACTORY_HPP_ */
