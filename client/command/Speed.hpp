/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Speed
*/

#ifndef SPEED_HPP_
    #define SPEED_HPP_

    #include "ClientCommand.hpp"
    #include "../../common/command/Speed.hpp"
    
    class ClientCommandSpeed : public ClientCommand, public CommandSpeed {
        public:
            ClientCommandSpeed(Packet &packet) : CommandSpeed(packet) {};
            ClientCommandSpeed(int id, float speed, int jumpacking) : CommandSpeed(id, speed, jumpacking) {};
            void print(bool isSend) const override {CommandSpeed::print(isSend);};
            void apply(GameState &g) override;
    };

#endif /* !SPEED_HPP_ */
