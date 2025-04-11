/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** CommandFactory
*/

#ifndef COMMANDFACTORY_HPP_
    #define COMMANDFACTORY_HPP_

#include "../../common/Packet.hpp"
#include "ICommand.hpp"
#include <memory>
#include <unordered_map>
#include <functional>

class CommandFactory {
    public:
        CommandFactory();
        ~CommandFactory();

        void registerCommand(PacketType type, std::function<std::unique_ptr<ICommand>(Packet &)> buildFunction);
        std::unique_ptr<ICommand> createCommand(Packet &packet);

    private:
        std::unordered_map<PacketType, std::function<std::unique_ptr<ICommand>(Packet &)>> commandMap;
};;

#endif /* !COMMANDFACTORY_HPP_ */
