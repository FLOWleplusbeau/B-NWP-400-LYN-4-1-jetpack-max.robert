/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** CommandFactory
*/

#include "../include/CommandFactory.hpp"

CommandFactoryRegistry &CommandFactoryRegistry::instance() {
    static CommandFactoryRegistry registry;
    return registry;
}

void CommandFactoryRegistry::registerFactory(PacketType type, std::unique_ptr<ICommandFactory> factory) {
    factories[static_cast<int>(type)] = std::move(factory);
}

std::unique_ptr<ICommand> CommandFactoryRegistry::createCommand(Packet &packet) {
    int type = packet.readInt();
    auto it = factories.find(type);
    if (it != factories.end()) {
        return it->second->createCommand(packet);
    }
    return nullptr;
}

