/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** CommandFactory
*/

#ifndef COMMANDFACTORY_HPP_
    #define COMMANDFACTORY_HPP_

#include "Packet.hpp"
#include <memory>
#include <unordered_map>
#include "ICommand.hpp"

class ICommandFactory {
    public:
        virtual ~ICommandFactory() = default;
        virtual std::unique_ptr<ICommand> createCommand(Packet &packet) = 0;
};

class CommandFactoryRegistry {
    public:
        static CommandFactoryRegistry &instance();
        void registerFactory(PacketType type, std::unique_ptr<ICommandFactory> factory);
        std::unique_ptr<ICommand> createCommand(Packet &packet);

    private:
        std::unordered_map<int, std::unique_ptr<ICommandFactory>> factories;
};

#define REGISTER_COMMAND(TYPE, COMMAND_CLASS)                           \
class COMMAND_CLASS##Factory : public ICommandFactory {                 \
public:                                                                 \
    std::unique_ptr<ICommand> createCommand(Packet &packet) override {  \
        return std::make_unique<COMMAND_CLASS>(packet);                 \
    }                                                                   \
};                                                                      \
namespace {                                                             \
    struct COMMAND_CLASS##AutoRegister {                                \
        COMMAND_CLASS##AutoRegister() {                                 \
            CommandFactoryRegistry::instance().registerFactory(         \
                TYPE, std::make_unique<COMMAND_CLASS##Factory>());      \
        }                                                               \
    };                                                                  \
    static COMMAND_CLASS##AutoRegister global_##COMMAND_CLASS##_reg;    \
}

#endif /* !COMMANDFACTORY_HPP_ */
