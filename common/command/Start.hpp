/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Start
*/

#ifndef COMMAND_START_HPP_
    #define COMMAND_START_HPP_

#include "Command.hpp"
#include "../../common/Packet.hpp"

class CommandStart : public Command {
    public:
        CommandStart(Packet &packet);
        CommandStart();
    
        Packet getPacket() const override;
        void print(bool isSend) const override;
    protected:
};




#endif /* !COMMAND_START_HPP_ */
