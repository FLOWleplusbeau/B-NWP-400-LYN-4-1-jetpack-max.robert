/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Ready
*/

#ifndef COMMAND_READY_HPP_
    #define COMMAND_READY_HPP_

#include "Command.hpp"
#include "../../common/Packet.hpp"

    class CommandReady : public Command {
        public:
            CommandReady(Packet &packet);
            CommandReady(int id, int ready);
        
            Packet getPacket() const override;
            void print(bool isSend) const override;
        protected:
            int _id;
            int _ready;
    };


#endif /* !COMMAND_READY_HPP_ */
