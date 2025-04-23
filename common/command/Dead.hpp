/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Dead
*/

#ifndef COMMAND_DEAD_HPP_
    #define COMMAND_DEAD_HPP_

    #include "Command.hpp"
    #include "../../common/Packet.hpp"
    
class CommandDead : public Command {
    public:
        CommandDead(Packet &packet);
        CommandDead(int id);
    
        Packet getPacket() const override;
        void print(bool isSend) const override;
    protected:
        int _id;
};
    

#endif /* !COMMAND_DEAD_HPP_ */
