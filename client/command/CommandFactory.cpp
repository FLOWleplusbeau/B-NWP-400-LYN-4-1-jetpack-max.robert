/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** CommandFactory
*/

#include "CommandFactory.hpp"
#include "MoveCommand.hpp"
#include "../../common/Packet.hpp"

CommandFactory::CommandFactory() {
    registerCommand(PacketType::MOVE, [](Packet& p) { return std::make_unique<MoveCommand>(p); });
}

CommandFactory::~CommandFactory() {}

void CommandFactory::registerCommand(PacketType type, std::function<std::unique_ptr<ICommand>(Packet &)> buildFunction) {
    commandMap[type] = buildFunction;
}

std::unique_ptr<ICommand> CommandFactory::createCommand(Packet &packet) {
    PacketType type = static_cast<PacketType>(packet.readInt());
    auto it = commandMap.find(type);
    if (it != commandMap.end()) {
        return it->second(packet);
    }
    return nullptr;
}