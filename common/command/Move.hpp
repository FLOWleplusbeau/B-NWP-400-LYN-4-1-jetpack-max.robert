/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** CommandMove
*/

#ifndef COMMANDMOVE_HPP_
    #define COMMANDMOVE_HPP_

#include "Command.hpp"
#include "../../common/Packet.hpp"

class CommandMove : public Command {
    public:
        CommandMove(Packet &packet);
        CommandMove(int id, int x, int y);
    
        Packet getPacket() const override;
        void print(bool isSend) const override;
    protected:
        int _id;
        int _x;
        int _y;
};



#endif /* !COMMANDMOVE_HPP_ */
