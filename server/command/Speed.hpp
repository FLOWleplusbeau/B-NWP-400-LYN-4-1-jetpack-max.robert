/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Speed
*/

#ifndef SPEED_HPP_
    #define SPEED_HPP_

    #include "ServerCommand.hpp"
    #include "../../common/command/Speed.hpp"
    
    class ServerCommandSpeed : public ServerCommand, public CommandSpeed {
        public:
            ServerCommandSpeed(Packet &packet) : CommandSpeed(packet) {};
            ServerCommandSpeed(int id, float speed, int jetpacking) : CommandSpeed(id, speed, jetpacking) {};
            void print(bool isSend) const override { CommandSpeed::print(isSend); };
            void apply(Server &s) override;
    };

#endif /* !SPEED_HPP_ */
